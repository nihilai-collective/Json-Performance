
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16114.8 | 0.24509 | 737.851ms | 3643 | 640 | 178.689 | 215.592 | 0.023911 | 0.376152 | 1.2885 | 0.183091 | 0.000274499 | 3.64569e-05 | 1.93007e-05 | 1(Win) | true |
| Glaze | 4636.34 | 0.209789 | 795.267ms | 3682 | 640 | 1615.7 | 757.37 | 0.169502 | 1.16798 | 3.92205 | 0.637154 | 0.000274138 | 1.44283e-05 | 8.48724e-07 | 2(Loss) | true |
| simdjson (reflection) | 519.895 | 0.0966757 | 1402.2ms | 3643 | 2560 | 106847 | 6682.57 | 0.0224297 | 9.83442 | 36.0292 | 7.55368 | 0.0138626 | 0.000132639 | 5.35059e-05 | 3(Loss) | true |
