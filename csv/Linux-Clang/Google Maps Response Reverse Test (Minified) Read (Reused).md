
----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 812.254 | 0.0319757 | 2174.96ms | 11812 | 4890 | 96163.9 | 13868.6 | 0.470363 | 6.29986 | 28.2411 | 5.70742 | 0.0145408 | 3.93174e-05 | 2.20219e-05 | 1(Win) | true |
| simdjson (ondemand) | 743.115 | 0.0290605 | 2298.5ms | 11812 | 2560 | 49679.8 | 15158.9 | 0.0040481 | 6.83899 | 32.0097 | 5.86099 | 0.0131368 | 2.51003e-05 | 9.0943e-06 | 2(Loss) | true |
