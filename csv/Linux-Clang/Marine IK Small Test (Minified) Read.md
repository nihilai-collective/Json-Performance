
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 835.91 | 0.0608055 | 1249.34ms | 4604 | 4890 | 49882.2 | 5252.62 | 0.0929817 | 6.16161 | 25.4483 | 5.02498 | 0.00300175 | 0.000104248 | 3.65113e-05 | 1(Win) | true |
| simdjson (ondemand) | 697.023 | 0.0338746 | 1356.09ms | 4604 | 2560 | 11656.4 | 6299.24 | 0.093005 | 7.44872 | 30.0691 | 5.29018 | 0.00526292 | 0.000189713 | 0.000106989 | 2(Loss) | true |
