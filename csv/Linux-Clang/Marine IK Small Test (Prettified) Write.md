
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6604.32 | 0.11947 | 1102.13ms | 24893 | 4890 | 90182.4 | 3594.59 | 0.17942 | 0.773037 | 2.74652 | 0.451814 | 0.000216748 | 2.37088e-05 | 1.08111e-05 | 1(Win) | true |
| Glaze | 3558.94 | 0.0988596 | 1407.45ms | 24579 | 4890 | 207316 | 6586.33 | 0.270584 | 1.42462 | 3.73681 | 0.480492 | 0.000421994 | 2.82134e-05 | 1.36616e-05 | 2(Loss) | true |
