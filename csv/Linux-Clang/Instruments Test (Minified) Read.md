
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1588.61 | 0.0528836 | 7264.87ms | 108313 | 640 | 756747 | 65022.6 | 0.141528 | 3.21113 | 14.6495 | 2.76706 | 0.00368598 | 1.0502e-05 | 5.87129e-06 | 1(Win) | true |
| simdjson (ondemand) | 1446.22 | 0.0265672 | 7891.95ms | 108313 | 4890 | 1.76072e+06 | 71424.2 | 0.00278203 | 3.51511 | 16.4151 | 2.44024 | 0.00640254 | 1.98112e-05 | 1.20929e-05 | 2(Loss) | true |
