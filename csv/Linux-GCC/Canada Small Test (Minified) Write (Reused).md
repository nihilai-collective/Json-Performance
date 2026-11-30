
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1800.4 | 0.0925228 | 957.86ms | 4630 | 640 | 3295.35 | 2452.51 | 0.00923712 | 2.90314 | 9.67948 | 0.862851 | 0.00120917 | 1.99109e-05 | 1.01242e-06 | 1(Win) | true |
| simdjson (reflection) | 1769.3 | 0.0775901 | 962.052ms | 4630 | 80 | 299.959 | 2495.62 | 0.0571325 | 2.95959 | 9.84125 | 0.57041 | 0.000215983 | 5.39957e-06 | 0 | 2(Loss) | true |
| Glaze | 1678.17 | 0.109231 | 981.479ms | 4630 | 640 | 5286.43 | 2631.14 | 0.243418 | 3.11026 | 9.48315 | 0.60432 | 0.000275715 | 2.56479e-05 | 1.04617e-05 | 3(Loss) | true |
