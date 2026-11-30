
----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4628.35 | 0.0461206 | 748.987ms | 1691 | 640 | 16.5273 | 348.431 | 0.0976641 | 1.23662 | 4.41573 | 0.712596 | 0.00118273 | 1.75562e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4169.45 | 0.0976307 | 749.22ms | 1691 | 1280 | 182.521 | 386.781 | 0.135955 | 1.36001 | 5.10999 | 0.715553 | 0.000592752 | 3.46504e-05 | 1.43221e-05 | 2(Loss) | true |
