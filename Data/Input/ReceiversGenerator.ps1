$script_path = $PSScriptRoot

$default_file_name = "Receivers.txt"
$file_name = $null

if ($($args.Count) -eq 0) { $file_name = $default_file_name }
if ($($args.Count) -gt 0) { $file_name = $args[0] }
$file_path = $script_path + "\" + $file_name
try {
	Clear-Content -Path $file_path
}
catch {
	Write-Host "Can't find file $filename. Clearing document passed."
}

# reading info above X.
$info  = Read-Host "Enter x start"
$x_start  = $null
$status  = [double]::TryParse($info, [ref]$x_start)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to double.") }
$info  = Read-Host "Enter x end"
$x_end  = $null
$status  = [double]::TryParse($info, [ref]$x_end)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to double.") }
$info  = Read-Host "Enter receivers amount above X line: "
$x_amount  = $null
$status  = [int]::TryParse($info, [ref]$x_amount)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to int.") }
if ($x_start > $x_end) { Throw [System.Exception]::new("Start value ($x_start) is greater that end value ($x_end).") }
if ($x_amount -le 0) { Throw [System.Exception]::new("Amount of receivers above x ($x_amount)  must be non-negative.") }

# reading info above Y.
$info  = Read-Host "Enter y start"
$y_start  = $null
$status  = [double]::TryParse($info, [ref]$y_start)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to double.") }
$info  = Read-Host "Enter y end"
$y_end  = $null
$status  = [double]::TryParse($info, [ref]$y_end)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to double.") }
$info  = Read-Host "Enter receivers amount above Y line"
$y_amount  = $null
$status  = [int]::TryParse($info, [ref]$y_amount)
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to int.") }
if ($y_start > $y_end) { Throw [System.Exception]::new("Start value ($y_start) is greater that end value ($y_end).") }
if ($y_amount -le 0) { Throw [System.Exception]::new("Amount of receivers above y ($y_amount)  must be non-negative.") }

$x_step = ($x_end - $x_start) / [double]($x_amount - 1)
$y_step = ($y_end - $y_start) / [double]($y_amount - 1)

$max_radius = 0.5 * [Math]::Min($x_step, $y_step)

$info = Read-Host "Enter receivers loop radius (it MUST BE LESS than $max_radius): "
$radius = $null
$status = [double]::TryParse($info, [ref]$radius) 
if (-not $status) { Throw [System.Exception]::new("Failed to convert $info to double.") }
if ($radius -ge $max_radius) { Throw [System.Exception]::new("Radius ($radius) must be less than max radius ($max_radius).") }


$receivers_amount = $x_amount * $y_amount
Add-Content -Path $file_path -Value "[Receivers amount] $receivers_amount" 
for ($j = 0; $j -le $y_amount - 1; $j++) {
	for ($i = 0; $i -le $x_amount - 1; $i++) {
		$x_value = ([double]($x_start + $i * $x_step)).ToString("E6", [System.Globalization.CultureInfo]::InvariantCulture)
		$y_value = ([double]($y_start + $j * $y_step)).ToString("E6", [System.Globalization.CultureInfo]::InvariantCulture)
		$radius_str = ($radius).ToString("E6", [System.Globalization.CultureInfo]::InvariantCulture)
		$to_write = $x_value + " " + $y_value + " " + $radius_str
		Add-Content -Path $file_path -Value $to_write
	}
}
