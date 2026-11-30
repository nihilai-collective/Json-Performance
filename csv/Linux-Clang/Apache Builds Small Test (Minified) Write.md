
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9960.84 | 0.266337 | 758.418ms | 2632 | 4890 | 2202.68 | 251.994 | 0.155192 | 0.584121 | 1.93579 | 0.308511 | 0.000383513 | 3.28659e-05 | 3.34098e-06 | 1(Win) | true |
| Glaze | 3372.09 | 0.141697 | 810.782ms | 2632 | 4890 | 5440.09 | 744.366 | 0.0322116 | 1.5674 | 4.81345 | 0.75266 | 0.000391905 | 7.24915e-05 | 8.77978e-06 | 2(Loss) | true |
