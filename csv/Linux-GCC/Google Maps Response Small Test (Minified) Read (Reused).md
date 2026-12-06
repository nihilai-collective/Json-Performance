
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1531.87 | 0.0777843 | 1018.55ms | 4390 | 80 | 361.544 | 2733.03 | 0.0776923 | 3.41436 | 16.0483 | 2.87472 | 0.00140376 | 5.69476e-05 | 2.84738e-05 | 1(Win) | true |
| simdjson (ondemand) | 1225.55 | 0.0959134 | 1088.08ms | 4390 | 80 | 858.854 | 3416.14 | 0.0501046 | 4.25509 | 17.8244 | 3.27358 | 0.00267938 | 4.27107e-05 | 8.54214e-06 | 2(Loss) | true |
