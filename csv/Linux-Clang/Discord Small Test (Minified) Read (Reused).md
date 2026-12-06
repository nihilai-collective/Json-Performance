
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1848.53 | 0.160559 | 994.848ms | 4857 | 40 | 647.461 | 2505.78 | 0.0549034 | 2.83327 | 11.7937 | 2.09903 | 0.00168314 | 1.54416e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1590.64 | 0.0455881 | 1034.81ms | 4857 | 4890 | 8617.94 | 2912.03 | 0.0958181 | 3.26756 | 13.2345 | 2.11736 | 0.00137617 | 5.63772e-05 | 1.02734e-05 | 2(Loss) | true |
