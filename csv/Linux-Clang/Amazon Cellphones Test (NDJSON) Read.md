
----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4856.22 | 0.0264864 | 6186.81ms | 277673 | 4890 | 1.02006e+06 | 54530 | 0.0903267 | 1.04059 | 4.24249 | 0.696725 | 0.00471241 | 4.44536e-06 | 2.8693e-06 | 1(Win) | true |
| simdjson (ondemand) | 4218.24 | 0.116525 | 7021.81ms | 277673 | 320 | 1.71235e+06 | 62777.3 | 0.0107684 | 1.19812 | 4.65246 | 0.757388 | 0.00311617 | 3.09492e-06 | 2.13831e-06 | 2(Loss) | true |
