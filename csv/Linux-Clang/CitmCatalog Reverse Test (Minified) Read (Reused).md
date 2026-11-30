
----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 744.572 | 0.0411753 | 8650.01ms | 500299 | 320 | 2.22777e+07 | 640801 | 0.0255415 | 6.78811 | 34.5638 | 7.15798 | 0.0160487 | 0.00772304 | 4.94204e-05 | 1(Win) | true |
| simdjson (ondemand) | 434.326 | 0.0533068 | 7250.03ms | 500299 | 320 | 1.09735e+08 | 1.09854e+06 | 0.02028 | 11.6426 | 64.4543 | 12.8073 | 0.0278004 | 0.0175055 | 0.000195433 | 2(Loss) | true |
