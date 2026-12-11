#define AppVersion "0.1.0"
#ifndef ReleaseRoot
  #define ReleaseRoot "..\build-msvc"
#endif

[Setup]
AppId={{F8D7B9A0-8F0B-4BA7-9A3E-5E7AF3B9C001}
AppName=Buzzy Beats Plugin Bundle
AppVersion={#AppVersion}
AppPublisher=Buzzy Beat Music Studio
AppPublisherURL=https://buzzybeatmusicstudio.com
DefaultDirName={autopf}\Buzzy Beat Music Studio
DefaultGroupName=Buzzy Beats
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputDir=D:\BuzzyBeatInstallers
OutputBaseFilename=BuzzyBeats-Bundle-{#AppVersion}-Windows-x64
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
DisableProgramGroupPage=yes
ChangesAssociations=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop link to the documentation"; GroupDescription: "Additional shortcuts:"

[Files]
Source: "{#ReleaseRoot}\BuzzyGain_artefacts\Release\VST3\Buzzy Gain.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Gain.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyEcho_artefacts\Release\VST3\Buzzy Echo.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Echo.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzySpace_artefacts\Release\VST3\Buzzy Space.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Space.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyEQ_artefacts\Release\VST3\Buzzy EQ.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy EQ.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyDynamics_artefacts\Release\VST3\Buzzy Dynamics.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Dynamics.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyTune_artefacts\Release\VST3\Buzzy Tune.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Tune.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyComplete_artefacts\Release\VST3\Buzzy Complete.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Complete.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyDeEsser_artefacts\Release\VST3\Buzzy De-Esser.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy De-Esser.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyNoiseReduction_artefacts\Release\VST3\Buzzy Noise Reduction.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Noise Reduction.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyLimiter_artefacts\Release\VST3\Buzzy Limiter.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Limiter.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzySaturator_artefacts\Release\VST3\Buzzy Saturator.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Saturator.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#ReleaseRoot}\BuzzyStereoShaper_artefacts\Release\VST3\Buzzy Stereo Shaper.vst3\*"; DestDir: "{commoncf}\VST3\Buzzy Stereo Shaper.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\README.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\ECOSYSTEM_REPORT.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\TUNE_BLOCKER.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\DEVELOPMENT_ROADMAP.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\RELEASE_CHECKLIST.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\THIRD_PARTY_LICENSES.md"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "..\THIRD_PARTY_LICENSES.txt"; DestDir: "{app}\Documentation"; Flags: ignoreversion

[Icons]
Name: "{group}\Buzzy Beats Documentation"; Filename: "{app}\Documentation"
Name: "{commondesktop}\Buzzy Beats Documentation"; Filename: "{app}\Documentation"; Tasks: desktopicon

[UninstallDelete]
Type: filesandordirs; Name: "{app}\Documentation"
