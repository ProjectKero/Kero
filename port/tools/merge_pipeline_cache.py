#!/usr/bin/env python3
"""Merges Aurora pipeline caches into port/data/initial_pipeline_cache.db.

Each run of the game records the pipelines it draws with in its own
pipeline_cache.db (in the game's data folder: ~/.local/share/Kero on Linux,
~/Library/Application Support/Kero on macOS, %APPDATA%\\Kero on Windows).
The cache holds pipeline descriptions, not compiled shaders, so a cache
from any platform serves every platform. The shipped cache is merged into
each player's at startup, and its pipelines are built before they are
first needed instead of stalling the frame that first draws with them.

    merge_pipeline_cache.py <pipeline_cache.db> [more...]

Pipelines already in the shipped cache are kept; new ones are added.
"""
import sqlite3
import sys
from pathlib import Path

SHIPPED = Path(__file__).resolve().parent.parent / "data" / "initial_pipeline_cache.db"
SCHEMA = 1  # Aurora's PipelineCacheSchema


def create(path):
    db = sqlite3.connect(path)
    db.executescript(f"""
        CREATE TABLE IF NOT EXISTS aurora_schema(value INTEGER);
        CREATE TABLE IF NOT EXISTS pipeline_cache (
          type INTEGER NOT NULL,
          hash INTEGER NOT NULL,
          config_version INTEGER NOT NULL,
          config_size INTEGER NOT NULL,
          config BLOB NOT NULL,
          first_frame_used INTEGER NOT NULL,
          PRIMARY KEY (type, hash)
        );
        DELETE FROM aurora_schema;
        INSERT INTO aurora_schema VALUES ({SCHEMA});
    """)
    return db


def main():
    sources = sys.argv[1:]
    if not sources or sources[0] in ("-h", "--help"):
        print(__doc__)
        return 0 if sources else 2
    SHIPPED.parent.mkdir(exist_ok=True)
    out = create(SHIPPED)
    before = out.execute("SELECT COUNT(*) FROM pipeline_cache").fetchone()[0]
    for source in sources:
        # Opening read-only also reads a cache the game left a write-ahead log beside.
        db = sqlite3.connect(f"file:{Path(source).resolve()}?mode=ro", uri=True)
        schema = db.execute("SELECT value FROM aurora_schema").fetchone()
        if schema is None or schema[0] != SCHEMA:
            print(f"{source}: not an Aurora pipeline cache of schema {SCHEMA}; skipped")
            continue
        rows = db.execute("SELECT type, hash, config_version, config_size, config, first_frame_used "
                          "FROM pipeline_cache").fetchall()
        out.executemany("INSERT OR IGNORE INTO pipeline_cache VALUES (?, ?, ?, ?, ?, ?)", rows)
        print(f"{source}: {len(rows)} pipelines")
        db.close()
    out.commit()
    after = out.execute("SELECT COUNT(*) FROM pipeline_cache").fetchone()[0]
    out.execute("VACUUM")
    out.close()
    print(f"{SHIPPED}: {after} pipelines ({after - before} new)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
