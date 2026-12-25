# Legt abwechselnd zwei Flash-Adressen statisch auf den Bus, die sich nur in Bit $bit unterscheiden.
# Aufruf: openocd -f pxa.cfg -c "set bit 19; set secs 600" -f toggle.tcl
init
reset halt
adapter speed 1000
if {![info exists base]} { set base 0x00a01230 }
set other [expr {$base ^ (1<<$bit)}]
set end [expr {[clock seconds] + $secs}]
while {[clock seconds] < $end} {
  foreach {a lvl} [list $base 0 $other 1] {
    echo "[clock format [clock seconds] -format %H:%M:%S] Bit $bit = $lvl"
    for {set i 0} {$i < 50} {incr i} { read_memory $a 32 1; sleep 100 }
  }
}
adapter speed 300
reset run
shutdown
