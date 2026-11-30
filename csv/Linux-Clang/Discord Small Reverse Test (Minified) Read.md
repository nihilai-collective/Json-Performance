
----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 737.554 | 0.0555185 | 1359.95ms | 4857 | 2560 | 31121.8 | 6280.22 | 0.101239 | 6.91566 | 29.6389 | 5.97015 | 0.00659623 | 7.06937e-05 | 1.30289e-05 | 1(Win) | true |
| simdjson (ondemand) | 229.255 | 0.136237 | 2747.45ms | 4857 | 80 | 60614.9 | 20204.6 | 0.168242 | 22.2576 | 115.811 | 22.316 | 0.0448682 | 0.000182726 | 0.000141548 | 2(Loss) | true |
