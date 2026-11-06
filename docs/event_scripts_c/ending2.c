// ending2.db: 1 events, 0 subroutines (0 script starts, 0 orphan functions); 38 code words, 38 emitted (1 unreachable) (tools/kerovm_decompile.py)

/* unreachable:
  00000  0x002a  OpNop
*/

event_0(arg0, arg1) {
    while (!IsEndingFinished()) {
        Wait(1);
    }
    SetEventFlag(22);
    LoadStage(7);
    end_event();
    end;
}
