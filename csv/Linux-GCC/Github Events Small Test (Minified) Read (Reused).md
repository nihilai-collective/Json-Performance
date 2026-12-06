
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1553.52 | 0.0521244 | 829.876ms | 1691 | 320 | 93.688 | 1038.07 | 0.00722443 | 3.45828 | 12.0739 | 2.1165 | 0.00118273 | 6.46807e-05 | 1.84802e-06 | 1(Win) | true |
| simdjson (ondemand) | 1386.3 | 0.0714617 | 842.093ms | 1691 | 160 | 110.571 | 1163.29 | 0.0828082 | 3.85229 | 13.6854 | 2.50976 | 0.000591366 | 9.6097e-05 | 0 | 2(Loss) | true |
