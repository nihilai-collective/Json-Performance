
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15195.2 | 0.0254887 | 7988.27ms | 1151920 | 1280 | 434647 | 72296.2 | 0.0410265 | 0.33289 | 1.86187 | 0.113597 | 0.000246586 | 0.00352841 | 3.72137e-06 | 1(Win) | true |
| simdjson (stage-1) | 13835.3 | 0.0192682 | 8756.34ms | 1151920 | 2560 | 599230 | 79402.6 | 0.0146432 | 0.367126 | 1.738 | 0.0731284 | 0.000109455 | 0.00558837 | 1.63993e-06 | 2(Loss) | true |
