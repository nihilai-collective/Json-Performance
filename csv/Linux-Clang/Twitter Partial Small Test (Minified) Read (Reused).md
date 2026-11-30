
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6063.8 | 0.219556 | 776.554ms | 2889 | 4890 | 4866.38 | 454.363 | 0.286434 | 0.90554 | 3.60609 | 0.505711 | 0.00035782 | 5.25228e-05 | 1.11841e-05 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6048.16 | 0.175315 | 775.177ms | 2889 | 160 | 102.049 | 455.538 | 0.396705 | 0.909571 | 3.60609 | 0.505711 | 0.000694444 | 2.16338e-05 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 5705.66 | 0.179265 | 781.49ms | 2889 | 4890 | 3664.24 | 482.883 | 0.282651 | 0.961662 | 3.72032 | 0.417792 | 0.000729797 | 3.80118e-05 | 6.58304e-06 | 3(Loss) | true |
| Glaze | 3068.3 | 0.358122 | 821.415ms | 2889 | 640 | 6618.22 | 897.944 | 0.0142667 | 1.71902 | 6.72897 | 1.21634 | 0.00035858 | 2.32563e-05 | 5.40845e-07 | 4(Loss) | true |
