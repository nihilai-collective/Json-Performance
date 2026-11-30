
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2764.5 | 0.0426782 | 1454.45ms | 18245 | 2560 | 18471.6 | 6294 | 0.0955416 | 1.85235 | 7.1812 | 1.27235 | 0.00148547 | 2.02967e-05 | 5.22403e-06 | 1(Win) | true |
| simdjson (reflection) | 2673.13 | 0.0317434 | 1470.92ms | 18245 | 4890 | 20876.8 | 6509.15 | 0.0751899 | 1.92592 | 7.61255 | 1.27049 | 0.000788843 | 3.1989e-05 | 1.51987e-05 | 2(Loss) | true |
| Jsonifier | 2442.92 | 0.038472 | 1530.07ms | 18245 | 4890 | 36717.1 | 7122.54 | 0.0230617 | 2.10934 | 7.36503 | 1.63661 | 0.00190757 | 4.27044e-05 | 2.54433e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2028.99 | 0.0343015 | 1681.62ms | 18245 | 4890 | 42311.8 | 8575.58 | 0.101165 | 2.54161 | 9.47935 | 1.71637 | 0.00189186 | 3.95436e-05 | 1.75189e-05 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2027.15 | 0.0359064 | 1666.99ms | 18245 | 2560 | 24316.3 | 8583.36 | 0.00465541 | 2.54296 | 10.8343 | 2.09542 | 0.00329467 | 1.78987e-05 | 5.90915e-06 | 4(Tie) | true |
