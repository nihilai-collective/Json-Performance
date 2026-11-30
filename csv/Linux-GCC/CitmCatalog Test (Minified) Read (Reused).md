
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1629.43 | 0.0387112 | 8552.8ms | 500299 | 1280 | 1.64465e+07 | 292816 | 0.0208556 | 3.09405 | 14.7727 | 2.69791 | 0.0115192 | 0.00868062 | 3.24775e-05 | 1(Win) | true |
| simdjson (ondemand) | 1286.37 | 0.15085 | 5258.09ms | 500299 | 80 | 2.50443e+07 | 370907 | 0.0250876 | 3.90114 | 16.5682 | 2.7845 | 0.0175798 | 0.0137308 | 4.24746e-05 | 2(Loss) | true |
