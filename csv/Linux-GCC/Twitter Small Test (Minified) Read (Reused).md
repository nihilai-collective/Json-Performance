
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2424.3 | 0.0568027 | 839.03ms | 2889 | 4890 | 2037.84 | 1136.48 | 0.0669296 | 2.19636 | 8.12426 | 1.37106 | 0.000350317 | 5.15318e-05 | 9.34367e-06 | 1(Win) | true |
| simdjson (ondemand) | 2180.2 | 0.060972 | 848.077ms | 2889 | 640 | 379.964 | 1263.72 | 0.0357456 | 2.44546 | 8.90204 | 1.45241 | 0.000446738 | 5.35436e-05 | 2.4338e-05 | 2(Loss) | true |
