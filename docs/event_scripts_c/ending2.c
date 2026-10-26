// ending2.db: 1 events, 0 subroutines (tools/kerovm_decompile.py)

event_0(arg0, arg1) {
    while (!IsEndingFinished()) {
        Wait(1);
    }
    SetEventFlag(22);
    RequestGameStateTransition(7);
    end_event();
    end;
}
