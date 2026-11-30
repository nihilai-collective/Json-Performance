
----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1686.2 | 0.136112 | 6867.5ms | 1922245 | 40 | 8.75895e+07 | 1.08717e+06 | 0.0274871 | 2.95225 | 11.6806 | 1.31544 | 0.00419685 | 0.0567959 | 5.96048e-05 | 1(Win) | true |
| Glaze | 647.589 | 0.204321 | 8449.98ms | 1833577 | 80 | 2.4351e+09 | 2.70023e+06 | 0.403046 | 7.86325 | 16.012 | 0.996536 | 0.00117728 | 0.0490526 | 0.00140042 | 2(Loss) | true |
