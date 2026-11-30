
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6415.65 | 0.0959413 | 9457.86ms | 10018896 | 160 | 3.26656e+08 | 1.48929e+06 | 0.0300325 | 0.779317 | 3.3001 | 0.515419 | 0.000913531 | 0.0248168 | 0.000520088 | 1(Win) | true |
| Glaze | 2911.97 | 0.225546 | 10185.9ms | 9930228 | 160 | 8.60864e+09 | 3.25216e+06 | 1.89875 | 1.72414 | 4.2167 | 0.48474 | 0.00102791 | 0.0752885 | 0.0191364 | 2(Loss) | true |
