
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13621 | 0.286491 | 796.371ms | 9249 | 4890 | 16830.8 | 647.57 | 0.638488 | 0.39311 | 1.33074 | 0.225862 | 0.000165961 | 1.48803e-05 | 3.405e-06 | 1(Win) | true |
| Glaze | 2701.78 | 0.187626 | 1070.15ms | 9249 | 2560 | 96054.2 | 3264.71 | 0.0866478 | 1.88757 | 3.87891 | 0.648071 | 0.000364017 | 2.91839e-05 | 4.94141e-06 | 2(Loss) | true |
