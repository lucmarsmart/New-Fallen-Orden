# 11 — Build & Packaging Checklist (UE 5.9, Win64)

Project: `C:\Proyectos\El juego definitivo\StarWarsUE59.uproject`
Output: `C:\Proyectos\El juego definitivo\Build_Final\` (git-ignored)

> Set `$UE` to your UE 5.9 install root (e.g. `C:\Program Files\Epic Games\UE_5.9`). Verify with `Test-Path "$UE\Engine\Build\BatchFiles\RunUAT.bat"`.

## 0. Pre-flight
- [ ] No `UnrealEditor*.exe` running (`Get-Process UnrealEditor*`), no lock on DDC.
- [ ] `git status` clean; `Data/*.json` parse (`Get-Content -Raw | ConvertFrom-Json`).
- [ ] Docs/04 Tripo budget total still <= 2,945 cr.
- [ ] Editor build compiles: `Build.bat StarWarsUE59Editor Win64 Development -Project=...`.
- [ ] Maps exist in `Content/Maps` (see cook list).

## 1. Map cook list (L00 + L01–L10)
```
/Game/Maps/L00_MainMenu_Sanctuary
/Game/Maps/L01_Bracca_Scrapyard
/Game/Maps/L02_Bogano_SunkenSpire
/Game/Maps/L03_Felucia_BiolumeCanopy
/Game/Maps/L04_Lothal_ImperialFoundry
/Game/Maps/L05_Tatooine_DuneSeaChase
/Game/Maps/L06_Ilum_ShatteredGlacier
/Game/Maps/L07_Dathomir_BloodCanyon
/Game/Maps/L08_Corellia_OrbitalDrydock
/Game/Maps/L09_Moraband_SithCatacombs
/Game/Maps/L10_Tython_KyberCitadel
```
> Also cook `/Game/Maps/L00_Transition` (TransitionMap); L00 name per `Config/DefaultEngine.ini` GameDefaultMap (L01–L10 names come from `Data/Levels_1_To_10.json`). Also confirm the main-menu map is set in `Config/DefaultEngine.ini`.

## 2. BuildCookRun — Development
```powershell
$UE = "C:\Program Files\Epic Games\UE_5.9"
& "$UE\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun `
  -project="C:\Proyectos\El juego definitivo\StarWarsUE59.uproject" `
  -noP4 -platform=Win64 -clientconfig=Development -serverconfig=Development `
  -build -cook -stage -pak -archive -compressed -utf8output -unattended -nosplash `
  -map="L00_MainMenu_Sanctuary+L01_Bracca_Scrapyard+L02_Bogano_SunkenSpire+L03_Felucia_BiolumeCanopy+L04_Lothal_ImperialFoundry+L05_Tatooine_DuneSeaChase+L06_Ilum_ShatteredGlacier+L07_Dathomir_BloodCanyon+L08_Corellia_OrbitalDrydock+L09_Moraband_SithCatacombs+L10_Tython_KyberCitadel" `
  -archivedirectory="C:\Proyectos\El juego definitivo\Build_Final\Dev" `
  *> "C:\Proyectos\El juego definitivo\Build_Final\buildcookrun_dev.log"
```

## 3. BuildCookRun — Shipping
```powershell
& "$UE\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun `
  -project="C:\Proyectos\El juego definitivo\StarWarsUE59.uproject" `
  -noP4 -platform=Win64 -clientconfig=Shipping -serverconfig=Shipping `
  -build -cook -stage -pak -archive -compressed -prereqs -utf8output -unattended -nosplash `
  -map="<same + list as above>" `
  -archivedirectory="C:\Proyectos\El juego definitivo\Build_Final\Shipping" `
  *> "C:\Proyectos\El juego definitivo\Build_Final\buildcookrun_ship.log"
```
(Also add `-iostore` for .utoc/.ucas output if the project has IoStore enabled.)

Success criteria: `$LASTEXITCODE -eq 0`, log ends with `BUILD SUCCESSFUL` / `AutomationTool exiting with ExitCode=0`, and `Build_Final\Shipping\Windows\StarWarsUE59.exe` exists.

## 4. Smoke test (required before zip)
- [ ] `StarWarsUE59.exe -windowed -ResX=1920 -ResY=1080 -log` reaches main menu (Aegis-9 hub).
- [ ] Chapter selector shows all 10 chapters unlocked; load L01, L03 (Zaruk mini-boss), L06 (Vex), L09 (Brakka), L10.
- [ ] No missing-asset / shader-compile errors in `Saved\Logs`.

## 5. Zip output
```powershell
$ts = Get-Date -Format "yyyyMMdd_HHmm"
$zip = "C:\Proyectos\El juego definitivo\Build_Final\StarWarsUE59_Win64_Shipping_$ts.zip"
Compress-Archive -Path "C:\Proyectos\El juego definitivo\Build_Final\Shipping\Windows\*" -DestinationPath $zip -CompressionLevel Optimal
(Get-Item $zip).Length / 1MB   # record size
Get-FileHash $zip -Algorithm SHA256
```
If > 2 GB, use `7z a -tzip` (Compress-Archive limit) and split ≤ 25 GB parts for Drive only if needed.

## 6. Google Drive upload check
- [ ] Upload the zip (and SHA256 text file) to a Drive folder `StarWarsUE59_Builds`.
- [ ] Verify: file listed, size equals local size, sharing = "Anyone with the link – Viewer" (or shared directly with Fedemars@gmail.com).
- [ ] Record the Drive file ID and share link.
- [ ] Do not rely on Gmail attachments for the zip (25 MB limit): link only.

## 7. Gmail delivery spec
| Field | Value |
|---|---|
| To | `Fedemars@gmail.com` |
| Subject | `Star Wars: Ash of the Archive — Build Win64 Shipping <yyyyMMdd_HHmm>` |
| Body | 1) Drive link; 2) zip size + SHA256; 3) how to run (`StarWarsUE59.exe`, Win10/11 x64, DX12, 16 GB RAM, RTX-class GPU); 4) features: 10 unlocked chapters, 3 Bounty Hunter mini-bosses (L3/L6/L9); 5) known issues; 6) git commit SHA from `origin/main`. |
| Attachments | none (link only); optionally `SHA256.txt` and `README` |
| Language | Spanish |
- [ ] Send, then confirm in Sent folder / delivery without bounce.
- [ ] Post final status (link, SHA256, commit SHA) to the swarm board.

## 8. Rollback / failure notes
- Cook failure: read `Saved\Logs\Cook-*.log` and the first `Error:` line in the RunUAT log; fix, re-run.
- Never commit `Build_Final/`, `Saved/`, `Intermediate/`, or `Content/` (see `.gitignore`).

