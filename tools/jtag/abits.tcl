init
reset halt
adapter speed 1000
proc rd {a} { return [format 0x%08x [lindex [read_memory $a 32 1] 0]] }
proc settled {a} { rd $a; sleep 300; return [rd $a] }
set base 0x00a01230
set t [clock milliseconds]; for {set i 0} {$i<20} {incr i} { rd $base }; echo "ZEIT pro Lesezugriff: [expr {([clock milliseconds]-$t)/20.0}] ms"
for {set b 2} {$b <= 24} {incr b} {
  set A $base; set B [expr {$base ^ (1<<$b)}]
  set refA [settled $A]; set refB [settled $B]
  set bad 0; set first ""
  for {set k 0} {$k < 6} {incr k} {
    settled $A
    set v [rd $B]
    if {$v ne $refB} { incr bad; if {$first eq ""} {set first $v} }
    settled $B
    set v [rd $A]
    if {$v ne $refA} { incr bad; if {$first eq ""} {set first $v} }
  }
  echo [format "BIT %2d (0x%07x): A=%s B=%s  Fehler %d/12 %s" $b [expr {1<<$b}] $refA $refB $bad $first]
}
adapter speed 300
reset run
shutdown
