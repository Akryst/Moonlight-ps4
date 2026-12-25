# Moonlight PS4 1.4.2

These changes are included in the 1.4.5 release.

## Changes

- Launch and reconnect retries preserve the running game. If the session has
  ended, return to the library to start the game again.
- Closing a game checks the active app ID in the background. You can browse
  while waiting. Starting another game or changing PCs waits for completion.
- Only tab changes fade, over 150 ms. Reduced motion skips the transition.
  Normal browsing draws directly into the display buffer.
- Switching PCs clears the previous Wake-on-LAN MAC and numeric game selection.
  Late catalog replies from the previous PC are ignored. A failed companion
  sync can retry on the next connection.
- Each connection attempt starts with fresh diagnostics and connection state.

## Console checks

1. Resume an existing game, interrupt the network during startup, then retry
   and cancel. Verify that the game remains open on the PC.
2. Disconnect during play with the quick menu open. Restore the network and
   check both automatic resume and returning to the library.
3. Confirm a close with a slow PC. Move across the library and switch tabs.
   Repeat with a different game running before confirming the close.
4. Switch PCs while the companion is busy. Check the library, selection and
   Wake-on-LAN destination after the old request finishes.
5. Navigate while artwork loads, with reduced motion both enabled and disabled.
   Verify that the selection stays visible and the screen does not flash.
