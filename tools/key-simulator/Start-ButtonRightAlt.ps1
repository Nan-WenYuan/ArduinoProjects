param(
  [string]$StateUrl = "http://192.168.31.153/state",
  [int]$PollIntervalMs = 80
)

$ErrorActionPreference = "Stop"

Add-Type @"
using System;
using System.Runtime.InteropServices;

public static class KeyboardNative {
  [DllImport("user32.dll", SetLastError = true)]
  public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, UIntPtr dwExtraInfo);
}
"@

$VK_RMENU = 0xA5
$KEYEVENTF_KEYUP = 0x0002
$isDown = $false

function Press-RightAlt {
  if (-not $script:isDown) {
    [KeyboardNative]::keybd_event([byte]$VK_RMENU, 0, 0, [UIntPtr]::Zero)
    $script:isDown = $true
    Write-Host "Right Alt DOWN"
  }
}

function Release-RightAlt {
  if ($script:isDown) {
    [KeyboardNative]::keybd_event([byte]$VK_RMENU, 0, $KEYEVENTF_KEYUP, [UIntPtr]::Zero)
    $script:isDown = $false
    Write-Host "Right Alt UP"
  }
}

try {
  Write-Host "Polling $StateUrl"
  Write-Host "Press Ctrl+C to stop."

  while ($true) {
    try {
      $state = Invoke-RestMethod -Uri $StateUrl -TimeoutSec 2

      if ($state.pressed -eq $true) {
        Press-RightAlt
      } else {
        Release-RightAlt
      }
    } catch {
      Release-RightAlt
      Write-Host "Read failed: $($_.Exception.Message)"
    }

    Start-Sleep -Milliseconds $PollIntervalMs
  }
} finally {
  Release-RightAlt
}
