; y recebe x1 (sem perder x1)
[a] if x1 != 0 goto b
    z2 <- z2 + 1
    if z2 != 0 goto c
[b] x1 <- x1 - 1
    y <- y + 1
    z1 <- z1 + 1
    z2 <- z2 + 1
    if z2 != 0 goto a
[c] if z1 != 0 goto d
    if z2 != 0 goto e
[d] z1 <- z1 - 1
    x1 <- x1 + 1
    if z2 != 0 goto c