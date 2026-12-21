# Refactoring notes

## What changed

- Added a standalone GameCore static library.
- Extracted A* from CustomClient into GameCore/AI/AStarPathfinder.
- Reused A* in the client debug visualizer and authoritative server enemy movement.
- Added tests for open-grid routes, obstacle detours, diagonal corner blocking, invalid input, and identical start/goal.
- Preserved SpNetCommon, packet IDs, GameWorld layout, and player action protocol.

## Review findings from AdvanceAI

1. GameClient.cpp mixes terminal UI, keyboard polling, input interpretation, network dispatch, local replicated state, and pathfinding.
2. GameServer.cpp mixes connection lifecycle, registration, spawning, world generation, action validation, turn scheduling, enemy AI, combat, and replication.
3. spNetMETA.h defines gameplay entities, inventory operations, attack queries, and GameWorld mutation while including networking/common details.
4. Old client A* used a variable-length stack array and forced debug printing; it also allowed coordinates <= Width / <= Height, though valid indices end at Width - 1 / Height - 1.
5. Enemy spawn uses rand() % dimension + 1, which can generate Width or Height and produce out-of-bounds coordinates.
6. CheckPlayerAction checks bounds with > instead of >= and should validate destination tiles consistently.
7. GameWorld::MakeApprovedAction falls through from Move into Attack because Move has no break.
8. message<T>::operator>> subtracts sizeof(DataType) without checking packet size. Raw-memory serialization assumes compatible layouts, padding, endianness, and object representation.
9. THSQueue::front() and back() return references after releasing the lock. wait() uses separate mutexes and a non-predicate wait, allowing missed wakeups.
10. server_interface::MessageClient resets the client pointer before erasing it, so it tries to erase nullptr instead of the original connection.
11. The Linux Premake filter passes the MSVC-only /MD option; the project remains effectively Windows/MSVC-oriented.
12. Inventory::RemoveItem compares item names without checking whether a slot is empty.

These issues are intentionally not all changed in this patch. Fixing protocol, turn flow, and gameplay rules together would make regressions harder to isolate.

## Build and test

1. Run GenerateVSProject.bat from the repository root.
2. Open the generated Visual Studio solution.
3. Build and run AsciiTerra_Tests in Debug.
4. Build AsciiTerra_Server and AsciiTerra_Client.
5. Start the server and then clients. Use the existing L key for the client path visualizer.

The repository targets C++17. GameCore uses standard C++17 headers and does not depend on Asio or Win32 APIs.

## Scope

This is an incremental extraction, not a complete rewrite. Packet IDs and Player, Enemy, Map, and GameWorld layouts are unchanged. The server remains authoritative and continues to broadcast EnemyAction.
