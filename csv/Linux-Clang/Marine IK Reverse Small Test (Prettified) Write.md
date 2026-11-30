
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6763.49 | 0.131099 | 1091.83ms | 24893 | 4890 | 103542 | 3510 | 0.227838 | 0.751563 | 2.74346 | 0.451934 | 0.000186721 | 2.39471e-05 | 9.91565e-06 | 1(Win) | true |
| Glaze | 3599.05 | 0.102065 | 1403.27ms | 24579 | 4890 | 216080 | 6512.93 | 0.393222 | 1.40677 | 3.7388 | 0.480248 | 0.000316828 | 2.06504e-05 | 8.65287e-06 | 2(Loss) | true |
