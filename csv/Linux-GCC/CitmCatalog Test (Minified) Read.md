
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10459.3 | 0.0154089 | 5289.72ms | 500299 | 4890 | 241605 | 45617 | 0.000713288 | 0.492053 | 2.53185 | 0.173934 | 1.3094e-05 | 4.86662e-06 | 3.87171e-06 | 1(Win) | true |
| simdjson (stage-1) | 9803.46 | 0.0380857 | 5511.01ms | 500299 | 160 | 54972.4 | 48668.8 | 0.0331725 | 0.515998 | 2.80238 | 0.112561 | 6.81093e-05 | 7.533e-06 | 3.07316e-06 | 2(Loss) | true |
