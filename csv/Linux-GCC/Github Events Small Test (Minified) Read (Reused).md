
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1586.38 | 0.182727 | 826.754ms | 1691 | 640 | 2208.3 | 1016.57 | 0.25302 | 3.37368 | 12.3927 | 2.29036 | 0.000597834 | 0.000145993 | 6.83767e-05 | 1(Win) | true |
| simdjson (ondemand) | 1415.24 | 0.0383562 | 838.445ms | 1691 | 4890 | 934.136 | 1139.5 | 0.0062713 | 3.7713 | 13.5571 | 2.46718 | 0.00139787 | 0.000104245 | 2.53961e-05 | 2(Loss) | true |
