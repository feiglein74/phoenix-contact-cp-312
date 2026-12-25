# Hält eine Flash-Adresse mit gesetztem Bit $bit dauerhaft auf dem Bus (10 Lesezugriffe pro Sekunde).
# Aufruf: openocd -f pxa.cfg -c "set bit 19; set secs 900; set base 0x00801230" -f hold.tcl
init
reset halt
adapter speed 1000
set a [expr {$base | (1<<$bit)}]
set end [expr {[clock seconds] + $secs}]
echo "[clock format [clock seconds] -format %H:%M:%S] halte Bit $bit = 1"
while {[clock seconds] < $end} { read_memory $a 32 1; sleep 100 }
adapter speed 300
reset run
shutdown
