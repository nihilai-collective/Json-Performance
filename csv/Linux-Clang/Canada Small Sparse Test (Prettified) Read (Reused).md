
----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12942.7 | 0.023589 | 797.209ms | 11579 | 1280 | 51.8465 | 853.188 | 0.0235275 | 0.415737 | 2.07531 | 0.222385 | 0.000172726 | 6.67966e-06 | 6.07242e-07 | 1(Win) | true |
| simdjson (ondemand) | 10678.4 | 0.136287 | 815.997ms | 11579 | 640 | 1271.2 | 1034.1 | 0.000453293 | 0.497749 | 2.35418 | 0.228344 | 0.000172726 | 2.96874e-06 | 2.69885e-07 | 2(Loss) | true |
