; Bubble Sort in SIMPLEX Assembly
; Sorts 5 numbers stored in memory

        ldc array      ; load base address of array
        stl 0          ; store in local 0

        ldc 5
        stl 1          ; n = 5

outer:  ldl 1
        adc -1
        stl 1          ; n = n-1

        brz done       ; if n==0 stop

        ldc 0
        stl 2          ; i = 0

inner:  ldl 2
        ldl 1
        sub
        brlz next_outer

        ldl 0
        ldl 2
        add
        stl 3          ; addr = base+i

        ldl 3
        ldnl 0         ; load arr[i]
        stl 4

        ldl 3
        adc 1
        ldnl 0         ; load arr[i+1]
        stl 5

        ldl 4
        ldl 5
        sub
        brlz no_swap

        ; swap
        ldl 5
        ldl 3
        stnl 0

        ldl 4
        ldl 3
        adc 1
        stnl 0

no_swap:
        ldl 2
        adc 1
        stl 2

        br inner

next_outer:
        br outer

done:   HALT

; Data section
array:  data 5
        data 3
        data 8
        data 1
        data 2