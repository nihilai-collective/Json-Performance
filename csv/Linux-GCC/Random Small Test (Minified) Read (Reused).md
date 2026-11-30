
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1730.75 | 0.0884578 | 1032.91ms | 4926 | 640 | 3689.55 | 2714.32 | 0.0554083 | 3.00941 | 12.9586 | 2.44214 | 0.00368865 | 3.33054e-05 | 7.61267e-06 | 1(Win) | true |
| simdjson (ondemand) | 1265.75 | 0.171894 | 1137.59ms | 4926 | 320 | 13024.5 | 3711.46 | 0.0663926 | 4.08119 | 15.8881 | 2.85688 | 0.00574947 | 4.31384e-05 | 5.7095e-06 | 2(Loss) | true |
