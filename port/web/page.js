/* Keys the game uses must not also scroll the page: the arrows (the control
 * stick) and Space (A) would otherwise move the page under the game. */
window.addEventListener('keydown', (e) => {
    const scrolls = ['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', ' ', 'PageUp', 'PageDown', 'Home', 'End'];
    if (scrolls.includes(e.key) && !(e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement)) {
        e.preventDefault();
    }
}, { capture: true });

/* Show whole stacks when the game traps; browsers keep only 10 frames. */
Error.stackTraceLimit = Infinity;
