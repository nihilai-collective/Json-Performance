
----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 9802.24 | 0.337024 | 9150.81ms | 7351818 | 80 | 4.64892e+08 | 715269 | 0.0112558 | 0.523064 | 2.49481 | 0.256655 | 0.000815438 | 0.0424119 | 0.000175326 | 1(Win) | true |
| Jsonifier (generic) | 9375.42 | 0.127448 | 9603.33ms | 7351818 | 320 | 2.90684e+08 | 747832 | 0.0511785 | 0.540926 | 2.25894 | 0.261913 | 0.00248095 | 0.0423811 | 0.000150285 | 2(Loss) | true |
