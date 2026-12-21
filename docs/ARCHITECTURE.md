# AsciiTerraRPG architecture

This branch starts a staged separation of gameplay from the client, server, and networking layers. It keeps packet identifiers and gameplay data layouts intact while extracting reusable pathfinding into GameCore.

## Dependency direction

    AsciiTerra_Client -----> GameCore <----- AsciiTerra_Server
           |                                  |
           +-------------> SpNetCommon <------+

GameCore must not depend on SpNetCommon, Asio, Win32 input, console I/O, or client/server classes.

## Intended modules

- GameCore / Domain: coordinates, map, tiles, actors, inventory, and gameplay state.
- GameCore / Gameplay: movement rules, action validation, combat, inventory, and turn transitions.
- GameCore / AI: target selection, pathfinding, and behaviour policies.
- SpNetCommon: transport, framing, queues, connection lifecycle, and serialization.
- AsciiTerra_Server: authoritative world state, validation, turn orchestration, simulation, and replication.
- AsciiTerra_Client: input mapping, local replica, console presentation, and player-intent submission.

## Current extraction

GameCore contains a standard-library-only A* implementation. It accepts a non-owning GridView and does not know about GameWorld, Map, StaticArray, network messages, or tile enums. The server adapts its map to this view and uses the first returned step for enemy movement. The client debug visualizer uses the same implementation; the old client-local A* implementation is removed.

Paths include start and goal. Diagonal movement costs sqrt(2), and the default policy prevents diagonal corner cutting. Invalid grids, blocked endpoints, out-of-bounds endpoints, and unreachable goals are reported explicitly.

The pathfinder is a pure query. It does not mutate actors, spend actions, select targets, or send messages. The server applies movement and replicates it using the existing EnemyAction payload.

## Next extraction stages

1. Move domain declarations from SpNetCommon/src/spNetMETA.h into GameCore/Domain and keep serialization adapters in a protocol module.
2. Move GameWorld mutation and action validation into GameCore/Gameplay source files.
3. Extract turn sequencing and enemy decision-making into GameCore services; keep transport callbacks in the server.
4. Extract terminal rendering and keyboard polling into client Input and Presentation modules.
5. Add protocol versioning and explicit serialization. Current message operators copy raw object memory and assume compatible layout, padding, endianness, and object representation.

Keep CoordVec and spNetMETA.h at the legacy boundary until their networking/common dependencies are removed.
