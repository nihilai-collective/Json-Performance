
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2945.62 | 0.0599709 | 1319.59ms | 18245 | 160 | 2007.87 | 5907.01 | 0.033446 | 1.7631 | 7.37024 | 1.33708 | 0.000936558 | 1.1647e-05 | 1.02768e-06 | 1(Win) | true |
| simdjson (ondemand) | 2458.01 | 0.0631999 | 1430.01ms | 18245 | 1280 | 25619.1 | 7078.81 | 0.0274071 | 2.07334 | 8.48746 | 1.37234 | 0.00153201 | 5.33108e-05 | 2.56492e-05 | 2(Loss) | true |
