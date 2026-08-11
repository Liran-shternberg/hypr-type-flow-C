import Quickshell
import Quickshell.Io

Item {
  id: root

  readonly property string daemonPath: root.manifest.__sourceDir + "/hypr-type-flow"

  property bool daemonStartedOnce: false

  Process {
    id: daemon
    command: [ root.daemonPath ]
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
