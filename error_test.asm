; Test file to generate assembler errors

start:  ldc 10
        adc
        ldx 5
        br loop

start:  add

loop:   stl
        HALT