
----
### Random Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 921.89 | 0.0658049 | 1317.18ms | 5094 | 1280 | 15391.7 | 5269.63 | 0.0635826 | 5.55531 | 24.1296 | 4.71319 | 0.00743844 | 3.31272e-05 | 3.06733e-06 | 1(Win) | true |
| simdjson (ondemand) | 578.888 | 0.0276985 | 1610.94ms | 5094 | 4890 | 26421 | 8391.98 | 0.00959602 | 8.83145 | 42.3088 | 7.4576 | 0.00992579 | 6.63999e-05 | 2.44483e-05 | 2(Loss) | true |
