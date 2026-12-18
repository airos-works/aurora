/* Copyright (C) 2026 KunanyiOS contributors. SPDX-License-Identifier: MIT */

#pragma once

namespace aurora {

// Started from Deskbar (a packaged app's launcher), the host has no wrapper
// script to set up the engine's environment, so it does so itself:
// - a private Mesa (AURORA_MESA_LIB, the engine bundle's mesa/lib, or Summit's
//   /boot/home/summit-mesa) must come before the system's in the engine's
//   processes: LIBRARY_PATH and glvnd's vendor file are set for them to
//   inherit.
// - WebKit finds WebProcess and NetworkProcess through WEBKIT_EXEC_PATH,
//   which is set to the bundle libWebKit was loaded from.
void UsePrivateLibraries();
void SetEngineExecutablePath();

// Summit's engine applies browser policies to every page it shows; an app's
// own pages are not a browser's, so those that Electron does not have are
// turned off here, before the first page is made:
// - Local Network Access (Summit #340): a page asks before it reaches this
//   computer or the local network, and with no one to ask (the host has no
//   permission prompt, Electron grants by default) it is refused. Its
//   check takes a frame with no response of its own (an about:srcdoc or
//   about:blank frame) for a public site, so such a frame cannot even
//   navigate to its own 127.0.0.1 server: pgAdmin's Query Tool submits its
//   form from one. SUMMIT_LOCAL_NETWORK_ACCESS=1 in the environment keeps it.
void UseApplicationEngineDefaults();

} // namespace aurora
