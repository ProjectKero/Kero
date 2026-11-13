/* Memory cards live under /save, which is kept in the browser's IndexedDB.
 * It is loaded before the game starts; port_card.c saves it after each
 * change to a card. */
Module.preRun = Module.preRun || [];
Module.preRun.push(() => {
    FS.mkdir('/save');
    FS.mount(IDBFS, {}, '/save');
    addRunDependency('kero-save');
    FS.syncfs(true, (error) => {
        if (error) {
            console.error('[kero] could not load the memory cards:', error);
        }
        removeRunDependency('kero-save');
    });
});
