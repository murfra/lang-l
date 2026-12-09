; Y <- X1:
    IF X1 != 0 GOTO A
    Z1 <- Z1 + 1
    IF Z1 != 0 GOTO E
[A] Y <- Y + 1
    X1 <- X1 - 1
    IF X1 != 0 GOTO A

; Z1 <- X2:
    IF X2 != 0 GOTO B
    Z2 <- Z2 + 1
    IF Z2 != 0 GOTO E
[B] Z1 <- Z1 + 1
    X2 <- X2 - 1
    IF X2 != 0 GOTO B

; Y <- Y + Z1:
[C] IF Z1 != 0 GOTO D
    Z2 <- Z2 + 1
    IF Z2 != 0 GOTO E
[D] Z1 <- Z - 1
    Y <- Y + 1
    Z2 <- Z2 + 1
    IF Z2 != 0 GOTO C