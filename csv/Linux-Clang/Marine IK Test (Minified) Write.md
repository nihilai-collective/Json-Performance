
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1717.06 | 0.0805768 | 6797.39ms | 1922245 | 160 | 1.1841e+08 | 1.06764e+06 | 0.338872 | 2.91758 | 11.6753 | 1.31543 | 0.00404745 | 0.0579546 | 9.53215e-05 | 1(Win) | true |
| Glaze | 635.796 | 0.134234 | 8576.41ms | 1833577 | 80 | 1.09038e+09 | 2.75031e+06 | 0.107206 | 7.90654 | 16.0115 | 0.996587 | 0.00106585 | 0.0821655 | 0.00037206 | 2(Loss) | true |
