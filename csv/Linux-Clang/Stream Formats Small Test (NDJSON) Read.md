
----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3747.35 | 0.141437 | 6166.95ms | 16002592 | 40 | 1.32714e+09 | 4.07255e+06 | 0.122832 | 1.35425 | 7.61693 | 1.22417 | 0.000788193 | 0.0338817 | 0.0036013 | 1(Win) | true |
| simdjson (ondemand) | 3196.85 | 0.14298 | 7190.89ms | 16002592 | 30 | 1.39768e+09 | 4.77384e+06 | 0.187129 | 1.59431 | 8.48831 | 1.2264 | 0.00145414 | 0.0371386 | 0.00217155 | 2(Loss) | true |
