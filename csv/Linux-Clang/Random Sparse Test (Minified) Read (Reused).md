
----
### Random Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2509.07 | 0.027692 | 5645.68ms | 461466 | 1280 | 3.01977e+06 | 175399 | 0.0996361 | 2.01581 | 10.1854 | 1.76464 | 0.0019507 | 0.000436081 | 1.02679e-05 | 1(Win) | true |
| simdjson (ondemand) | 1871.75 | 0.0635935 | 7225.16ms | 461466 | 40 | 894270 | 235121 | 0.0810097 | 2.70053 | 10.8215 | 1.63099 | 0.00609617 | 0.00409754 | 2.92546e-06 | 2(Loss) | true |
