import QtQuick
import Quickshell
import Quickshell.Io

Item {
  id: root

  property var manifest: null
  property bool daemonStartedOnce: false

  Process {
    id: daemon
    running: false
    onStarted: root.daemonStartedOnce = true
    onExited: (code, status) => {
      if (root.daemonStartedOnce) restartTimer.start()
    }
  }

  Timer {
    id: restartTimer
    interval: 500
    onTriggered: daemon.running = true
  }

  onManifestChanged: {
    if (!root.manifest) return
    daemon.command = [ "/bin/sh", Qt.resolvedUrl("run.sh").toString().replace("file://", "") ]
    daemon.running = true
  }
}