
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13199.3 | 0.685005 | 765.029ms | 4669 | 1280 | 6835.04 | 337.343 | 0.109422 | 0.428689 | 1.45856 | 0.2024 | 0.000215015 | 2.19198e-05 | 4.51783e-06 | 1(Win) | true |
| Glaze | 2674.34 | 0.129866 | 905.64ms | 4669 | 4890 | 22861.9 | 1664.97 | 0.0206177 | 1.92685 | 3.1949 | 0.397516 | 0.000236341 | 4.91428e-05 | 1.4629e-05 | 2(Loss) | true |
