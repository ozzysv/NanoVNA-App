# Portable storage (v1.2.8)

Run the executable from a writable folder, not Program Files. The application creates Config, Memory, Calibrations, Recordings, Commands and Logs alongside the executable. No installer is needed.

On first launch, known legacy root files are copied to their new folders only if the destination does not exist. Original files are retained. The `storage_version 1` entry in the Config settings file prevents repeated imports. It is committed only after migration succeeds (or the existing v1.2.8 marker confirms completion). An older `migration-v1.2.8.done` marker is removed after the INI update succeeds; no new marker is created. If the INI is deleted, migration may run again without overwriting existing destination files. Unknown or invalid storage versions are rejected to prevent a downgrade. Calibration and recording directories already have the same names.

Paths within the executable directory are stored relative to it; external absolute paths are retained. If a legacy installation was moved before upgrading, review its calibration and recording paths manually, since an old external absolute path cannot be distinguished reliably from an intentionally chosen external path.

The settings file is saved through a temporary file with a previous-version .bak copy. Open/save dialog folders are persisted on normal exit. The libusb loading mechanism is unchanged.

Windows build and runtime testing are required before release. Test first on a copy of the old installation.
