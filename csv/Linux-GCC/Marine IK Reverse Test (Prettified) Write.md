
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8505.91 | 0.0468014 | 7150.7ms | 10018896 | 80 | 2.21109e+07 | 1.12331e+06 | 0.0464592 | 0.593359 | 2.24913 | 0.303548 | 0.00105667 | 0.0250185 | 0.000225508 | 1(Win) | true |
| Glaze | 3611.38 | 0.208734 | 8121.31ms | 9930228 | 160 | 4.7938e+09 | 2.62233e+06 | 0.144061 | 1.38888 | 4.41557 | 0.474372 | 0.000782862 | 0.0416813 | 0.00386431 | 2(Loss) | true |
| simdjson (reflection) | 288.133 | 0.125333 | 9959.93ms | 10018896 | 30 | 5.1821e+10 | 3.3161e+07 | 0.388034 | 12.5672 | 35.9037 | 5.25876 | 0.0181149 | 0.267047 | 0.118318 | 3(Loss) | true |
