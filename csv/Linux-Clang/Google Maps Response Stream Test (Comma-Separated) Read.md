
----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1107.5 | 0.0842634 | 5735.1ms | 4203058 | 80 | 7.44062e+08 | 3.61927e+06 | 0.125056 | 4.55808 | 20.2085 | 3.8049 | 0.0188483 | 0.0883558 | 0.00213162 | 1(Win) | true |
| simdjson (ondemand) | 829.93 | 0.151323 | 7549.22ms | 4203058 | 30 | 1.60242e+09 | 4.82974e+06 | 0.0517431 | 6.07576 | 24.2941 | 4.35294 | 0.0257281 | 0.103919 | 0.00608831 | 2(Loss) | true |
