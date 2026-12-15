# Builds LegacyGPT.webclip from index.html + icon.png
$ErrorActionPreference = "Stop"
$dir = Split-Path -Parent $MyInvocation.MyCommand.Path
$out = Join-Path $dir "LegacyGPT.webclip"
New-Item -ItemType Directory -Force -Path $out | Out-Null

$html = [System.IO.File]::ReadAllText((Join-Path $dir "index.html"), [System.Text.Encoding]::UTF8)
$b64 = [Convert]::ToBase64String([System.Text.Encoding]::UTF8.GetBytes($html))
$dataUrl = "data:text/html;charset=utf-8;base64,$b64"

$plist = @"
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
	<key>ClassicMode</key>
	<false/>
	<key>FullScreen</key>
	<true/>
	<key>IconIsPrecomposed</key>
	<true/>
	<key>IconIsScreenShotBased</key>
	<false/>
	<key>IsRemovable</key>
	<true/>
	<key>Orientations</key>
	<integer>0</integer>
	<key>StatusBarStyle</key>
	<string>UIStatusBarStyleBlackOpaque</string>
	<key>Title</key>
	<string>LegacyGPT</string>
	<key>URL</key>
	<string>$dataUrl</string>
</dict>
</plist>
"@ -replace "`r`n","`n"

[System.IO.File]::WriteAllText((Join-Path $out "Info.plist"), $plist)
Copy-Item (Join-Path $dir "icon.png") (Join-Path $out "icon.png") -Force
Write-Host "Built $out (Info.plist=$((Get-Item "$out\Info.plist").Length) bytes, icon.png=$((Get-Item "$out\icon.png").Length) bytes)"
