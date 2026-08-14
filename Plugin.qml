import Quickshell
import Quickshell.Io

Item {
  id: root

  property bool daemonStartedOnce: false

  Process {
    id: daemon
    command: [ "/bin/sh", root.manifest.__sourceDir + "/run.sh" ]
    running: true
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
}
