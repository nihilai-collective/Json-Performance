
----
### Random Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1995.28 | 0.0452692 | 994.106ms | 5094 | 4890 | 5940.54 | 2434.76 | 0.0142346 | 2.61365 | 11.414 | 2.01099 | 0.00362125 | 3.78167e-05 | 8.79177e-06 | 1(Win) | true |
| simdjson (ondemand) | 1634.67 | 0.0852731 | 1051.53ms | 5094 | 1280 | 8220.36 | 2971.86 | 0.0791963 | 3.19654 | 12.9611 | 2.13231 | 0.00558316 | 2.51521e-05 | 2.14713e-06 | 2(Loss) | true |
