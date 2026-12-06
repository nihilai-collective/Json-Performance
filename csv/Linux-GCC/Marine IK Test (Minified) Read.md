
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 910.532 | 0.0777464 | 6006.64ms | 1834197 | 40 | 8.92323e+07 | 1.9211e+06 | 0.136678 | 2.71902 | 1(Win) | true |
| Jsonifier (two-stage) | 813.827 | 0.145835 | 6704.26ms | 1834197 | 30 | 2.94761e+08 | 2.14938e+06 | 0.0319915 | 3.04212 | 2(Loss) | true |
| simdjson (reflection) | 695.508 | 0.0632085 | 7847.06ms | 1834197 | 80 | 2.02176e+08 | 2.51503e+06 | 0.360948 | 3.55963 | 3(Loss) | true |
| Glaze | 673.758 | 0.100715 | 8140.85ms | 1834197 | 40 | 2.73482e+08 | 2.59622e+06 | 1.14815 | 3.67457 | 4(Loss) | true |
| simdjson (ondemand) | 574.27 | 0.221188 | 9550.04ms | 1834197 | 160 | 7.26278e+09 | 3.046e+06 | 0.270189 | 4.31114 | 5(Loss) | true |
