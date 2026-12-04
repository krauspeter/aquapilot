# Schreibt den Git-Stand als AQUAPILOT_GIT_REV in den Build (Boot-Log und Telemetrie).
# Ohne Git (z. B. Quellarchiv) bleibt der Wert "unknown".
import subprocess

Import("env")  # noqa: F821 – von PlatformIO bereitgestellt


def git_rev():
    try:
        rev = subprocess.check_output(
            ["git", "rev-parse", "--short=7", "HEAD"], stderr=subprocess.DEVNULL, text=True
        ).strip()
        dirty = subprocess.call(["git", "diff", "--quiet", "HEAD"], stderr=subprocess.DEVNULL)
        return rev + ("-dirty" if dirty else "")
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


env.Append(CPPDEFINES=[("AQUAPILOT_GIT_REV", '\\"%s\\"' % git_rev())])  # noqa: F821
