// ending.db: 1 events, 0 subroutines (tools/kerovm_decompile.py)

event_0(arg0, arg1) {
    while (!IsEndingFinished()) {
        Wait(1);
    }
    SetEventFlag(21);
    RequestGameStateTransition(7);
    end_event();
    end;
}
