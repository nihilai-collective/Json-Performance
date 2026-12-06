
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1128.64 | 0.0371824 | 1155.56ms | 5094 | 4890 | 12525.3 | 4304.3 | 0.0835497 | 4.56602 | 19.0534 | 3.52768 | 0.00407585 | 3.9302e-05 | 6.82466e-06 | 1(Win) | true |
| simdjson (ondemand) | 1050.87 | 0.118008 | 1184.41ms | 5094 | 160 | 4761.7 | 4622.84 | 0.0481075 | 4.94383 | 19.1871 | 3.25815 | 0.00428691 | 4.78504e-05 | 4.90773e-06 | 2(Loss) | true |
