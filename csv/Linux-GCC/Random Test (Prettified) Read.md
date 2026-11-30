
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1791.81 | 0.128434 | 5002.19ms | 728486 | 320 | 7.93534e+07 | 387729 | 0.155989 | 1.3816 | 1(Win) | true |
| Jsonifier (two-stage) | 1685.34 | 0.130374 | 5431.9ms | 728486 | 320 | 9.2427e+07 | 412224 | 0.18842 | 1.46888 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1567.89 | 0.217943 | 5759.13ms | 728486 | 40 | 3.73043e+07 | 443105 | 0.119139 | 1.57892 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1557.9 | 0.354539 | 5730.29ms | 728486 | 40 | 9.99884e+07 | 445945 | 0.484418 | 1.58905 | 3(Tie) | true |
| Glaze | 1266.91 | 0.317499 | 6942.36ms | 728486 | 30 | 9.09413e+07 | 548374 | 0.0477851 | 1.95408 | 5(Loss) | true |
