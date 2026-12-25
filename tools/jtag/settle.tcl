init
reset halt
adapter speed 1000
proc rd {a} { return [format 0x%08x [lindex [read_memory $a 32 1] 0]] }
proc settled {a} { rd $a; sleep 400; return [rd $a] }
set A 0x00a01230; set B 0x00a81230
set refA [settled $A]; set refB [settled $B]
echo "refA(Bit19=0)=$refA refB(Bit19=1)=$refB"
foreach {from to ref name} [list $A $B $refB "0->1" $B $A $refA "1->0"] {
  for {set k 0} {$k<4} {incr k} {
    settled $from
    set t0 [clock microseconds]; set n 0; set log ""
    while {$n < 400} { set v [rd $to]; incr n; if {$v eq $ref} break; if {$n<=3} {append log " $v"} }
    echo [format "BIT19 %s: richtig nach %d Lesezugriffen, %.1f ms (erste Werte:%s)" $name $n [expr {([clock microseconds]-$t0)/1000.0}] $log]
  }
}
# Pause ohne Zugriffe: reicht Warten allein?
foreach w {5 20 50 100 200} {
  settled $A; rd $B; sleep $w; set v [rd $B]
  echo "nach einem Zugriff + $w ms Pause: [expr {$v eq $refB ? {richtig} : {falsch}}]"
}
adapter speed 300
reset run
shutdown
