; Z3 <- X2:
     IF X2 != 0 GOTO A1
     Z2 <- Z2 + 1
     IF Z2 != 0 GOTO E
[A1] Z3 <- Z3 + 1
     X2 <- X2 - 1
     IF X2 != 0 GOTO A1

; O mesmo que Y <- X1, no entanto aqui Y pode ser != 0
[A2] IF X1 != 0 GOTO B1
     Z2 <- Z2 + 1
     IF Z2 != 0 GOTO C1
[B1] X1 <- X1 - 1
     Y1 <- Y2 + 1
     Z1 <- Z1 + 1
     Z2 <- Z2 + 1
     IF Z2 != 0 GOTO A2
[C1] IF Z1 != 0 GOTO D1
     Z2 <- Z2 + 1
     IF Z2 != 0 GOTO B2
[D1] Z1 <- Z1 - 1
     X1 <- X1 + 1
     IF Z2 != 0 GOTO C1

[B2] IF X1 != 0 GOTO C2
     IF Z3 != 0 GOTO E
[C2] Z3 <- Z3 - 1
     IF Z3 != 0 GOTO B1