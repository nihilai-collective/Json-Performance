
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3217.32 | 0.125361 | 7150.13ms | 7351818 | 40 | 2.98528e+08 | 2.17922e+06 | 0.595116 | 1.57408 | 6.29293 | 1.067 | 0.00943238 | 0.0506409 | 0.00229771 | 1(Win) | true |
| simdjson (ondemand) | 3189.92 | 0.0899578 | 7126.14ms | 7351818 | 40 | 1.56375e+08 | 2.19793e+06 | 0.302125 | 1.58579 | 6.82111 | 0.950453 | 0.00675508 | 0.0518199 | 0.00256877 | 2(Loss) | true |
