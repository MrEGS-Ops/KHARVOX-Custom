namespace KharvoxLauncher;

internal static class Program
{
    [STAThread]
    private static int Main(string[] args)
    {
        if (args.Length > 0 && args[0] == "--vr-intro") return VrIntroHost.Run(args.Skip(1).ToArray());
        if (args.Any(argument => string.Equals(argument, "--self-test-userdata",
                StringComparison.OrdinalIgnoreCase)))
            return LauncherUserData.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-cactus-hand-hud",
                StringComparison.OrdinalIgnoreCase)))
            return CactusHandHudRestore.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-retail-mods",
                StringComparison.OrdinalIgnoreCase)))
            return RetailVrDefaults.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-original-kharvox",
                StringComparison.OrdinalIgnoreCase)))
            return OriginalKharvoxSetup.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-user-mods",
                StringComparison.OrdinalIgnoreCase)))
            return DoomUserMods.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-save-protection",
                StringComparison.OrdinalIgnoreCase)))
            return DoomSaveProtection.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-doom-staging",
                StringComparison.OrdinalIgnoreCase)))
            return DoomResourceModSession.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-doom-overlap",
                StringComparison.OrdinalIgnoreCase)))
            return DoomModOverlapPreflight.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-custom-settings",
                StringComparison.OrdinalIgnoreCase)))
            return CustomModSettingsStore.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-config-marks",
                StringComparison.OrdinalIgnoreCase)))
            return KharvoxConfigMarks.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-mod-fingerprints",
                StringComparison.OrdinalIgnoreCase)))
            return KharvoxModContentFingerprints.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-resource-patcher",
                StringComparison.OrdinalIgnoreCase)))
            return KharvoxResourcePatcher.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-native-mod-generator",
                StringComparison.OrdinalIgnoreCase)))
            return FirstPartyDoomModGenerator.RunSelfTest() ? 0 : 1;
        if (args.Any(argument => string.Equals(argument, "--self-test-config-merge",
                StringComparison.OrdinalIgnoreCase)))
            return KharvoxSimpleConfigMerge.RunSelfTest();

        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);

        if (args.Any(argument => string.Equals(argument, "--self-test-ripshift-profile",
                StringComparison.OrdinalIgnoreCase)))
            return RipshiftProfileSelfTest.Run();
        if (args.Any(argument => string.Equals(argument, "--self-test-shoulder-weapon-lock",
                StringComparison.OrdinalIgnoreCase)))
            return GunslingerShoulderWeaponLock.RunSelfTest();
        if (args.Any(argument => string.Equals(argument, "--self-test-virtual-gunstock-lock",
                StringComparison.OrdinalIgnoreCase)))
            return VirtualGunstockGripCalibrationLock.RunSelfTest();

        if (args.Any(argument => string.Equals(argument, "--self-test-cactus-launcher",
                StringComparison.OrdinalIgnoreCase)))
            return typeof(MainForm).GetMethod("ShowCustomOptions",
                System.Reflection.BindingFlags.NonPublic | System.Reflection.BindingFlags.Instance)
                is null ? 0 : 1;

        if (args.Any(argument => string.Equals(argument, "--self-test", StringComparison.OrdinalIgnoreCase)))
            return SelfTest.Run();

        if (args.Any(argument => string.Equals(argument, "--intro", StringComparison.OrdinalIgnoreCase)))
        {
            using var intro = new CracktroForm();
            Application.Run(intro);
            return 0;
        }

        // A stable name, independent of build or installation directory.
        // Acquire before migrations, layer cleanup, or any game launch.
        // Internal VR intro and CI self-test modes above are not launchers.
        using var instance = new System.Threading.Mutex(false, @"Local\MrEGS.RIPSHIFT.Launcher");
        bool ownsInstance;
        try { ownsInstance = instance.WaitOne(0); }
        catch (System.Threading.AbandonedMutexException) { ownsInstance = true; }
        if (!ownsInstance)
        {
            MessageBox.Show("_RIPSHIFT is already running.", "_RIPSHIFT",
                MessageBoxButtons.OK, MessageBoxIcon.Information);
            return 0;
        }
        try
        {
            // Older packaged copies predate the mutex. Detect those as well.
            using (var current = System.Diagnostics.Process.GetCurrentProcess())
            {
                foreach (var name in new[] { "_RIPSHIFT", "RIPSHIFT", current.ProcessName }.Distinct(StringComparer.OrdinalIgnoreCase))
                {
                    var processes = System.Diagnostics.Process.GetProcessesByName(name);
                    try
                    {
                        if (processes.Any(p => IsEarlierLauncher(p, current)))
                        {
                            MessageBox.Show("_RIPSHIFT is already running.", "_RIPSHIFT",
                                MessageBoxButtons.OK, MessageBoxIcon.Information);
                            return 0;
                        }
                    }
                    finally { foreach (var process in processes) process.Dispose(); }
                }
            }
            return RunLauncher(args);
        }
        finally { instance.ReleaseMutex(); }
    }

    private static bool IsEarlierLauncher(System.Diagnostics.Process candidate, System.Diagnostics.Process current)
    {
        try
        {
            // A simultaneous, newer launch may still be displaying its
            // duplicate warning. It must not cause the mutex owner to exit.
            return candidate.Id != current.Id && !candidate.HasExited
                && candidate.SessionId == current.SessionId
                && candidate.StartTime < current.StartTime;
        }
        catch (InvalidOperationException) { return false; } // exited during enumeration
        catch (System.ComponentModel.Win32Exception) { return false; } // inaccessible process
    }

    private static int RunLauncher(string[] args)
    {
        // Migrate bridge-enabled launcher settings into portable UserData
        // before headless or GUI paths load any saved preferences.
        LauncherUserData.Migrate();
        // The normal GUI is measured separately from the headless -run path.
        var headlessRun = args.Any(argument => string.Equals(argument, "-run",
            StringComparison.OrdinalIgnoreCase));
        if (!headlessRun)
            LauncherStartupTrace.Begin();
        KharvoxRunner.DisableLayerRegistrationsOnExit();
        if (!headlessRun)
            LauncherStartupTrace.Mark("Layer registration cleanup complete");
        AppDomain.CurrentDomain.ProcessExit += (_, _) => KharvoxRunner.DisableLayerRegistrationsOnExit();
        Application.ApplicationExit += (_, _) => KharvoxRunner.DisableLayerRegistrationsOnExit();

        if (headlessRun)
            return RunSavedSettings();

        try
        {
            // Restore the original first-run installation picker, but keep
            // all regular gameplay configuration in KHARVOX VR itself.
            if (!OriginalKharvoxSetup.EnsureSelected()) return 0;
            // Direct RIPSHIFT VR launcher: no external Mod Manager or updater.
            // Preserve CactusVRStudios' original MainForm.cs unchanged.
            LauncherStartupTrace.Mark("MainForm construction begins");
            using (var window = new MainForm())
            {
                LauncherStartupTrace.Mark("MainForm constructor complete");
                window.HandleCreated += (_, _) =>
                    LauncherStartupTrace.Mark("MainForm HWND created");
                window.Load += (_, _) =>
                    LauncherStartupTrace.Mark("MainForm Load event complete");
                window.Shown += (_, _) =>
                    LauncherStartupTrace.Mark("MainForm Shown (first display)");
                window.Text = "_RIPSHIFT - KHARVOX Launcher";
                RipshiftLaunchProfileBridge.Watch(window);
                GunslingerShoulderWeaponLock.Watch(window);
                VirtualGunstockGripCalibrationLock.Watch(window);
                LauncherStartupTrace.Mark("RIPSHIFT VR profile and gunstock lock ready");
                Application.Run(window);
            }
            return 0;
        }
        catch (InvalidDataException ex)
        {
            MessageBox.Show(ex.Message, "_RIPSHIFT VR — Settings need repair",
                MessageBoxButtons.OK, MessageBoxIcon.Error);
            return 2;
        }
    }

    private static int RunSavedSettings()
    {
        var logPath = RuntimeStorage.LogPath("KHARVOX-launcher-run.log");
        var logLock = new object();
        void Log(string message)
        {
            try
            {
                lock (logLock)
                    File.AppendAllText(logPath, $"[{DateTime.Now:yyyy-MM-dd HH:mm:ss.fff}] {message}{Environment.NewLine}");
            }
            catch { /* The regular KHARVOX.log remains available if this optional log cannot be written. */ }
        }

        try { File.WriteAllText(logPath, string.Empty); } catch { }
        Log($"Launcher build={KharvoxRunner.BuildId} command=-run");

        try
        {
            KharvoxLaunchOptions options;
            using (var form = new MainForm())
            {
                RipshiftLaunchProfileBridge.Watch(form);
                options = form.CreateLaunchOptions();
            }

            Log("Loaded existing settings: " + options.DiagnosticSummary());
            // Constructing WinForms controls installs a synchronization context.
            // The headless path has no message loop to service continuations, so
            // run the existing asynchronous launcher on the thread pool.
            Task.Run(() => KharvoxRunner.LaunchAsync(options,
                    () => Log("Startup result=healthy; launcher is closing and DOOM remains running."),
                    message => Log("Status: " + message)))
                .GetAwaiter().GetResult();
            var supervisorRequired = CustomModSettingsStore.Load().SupervisorRequired;
            if (options.EnableBhaptics || options.UsePsvr2Toolkit || supervisorRequired)
            {
                Log("Helper services enabled; launcher remains their owner until DOOM exits.");
                // IsRunning performs supervisor/bridge cleanup after the
                // game exits; don't orphan helpers by exiting -run early.
                while (KharvoxRunner.IsRunning) Thread.Sleep(500);
                KharvoxRunner.StopBhapticsAsync().GetAwaiter().GetResult();
                KharvoxRunner.StopPsvr2Async().GetAwaiter().GetResult();
            }
            Log("ExitCode=0");
            return 0;
        }
        catch (Exception ex)
        {
            Log("Startup result=failed");
            Log(ex.ToString());
            Log("ExitCode=1");
            if (ex is HeadsetUnavailableException)
                MessageBox.Show(ex.Message, "KHARVOX – Headset unavailable", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            if (ex is RenderMemoryCapacityException)
                MessageBox.Show(ex.Message, "KHARVOX â€“ Render Scale too high",
                    MessageBoxButtons.OK, MessageBoxIcon.Error);
            return 1;
        }
    }
}
