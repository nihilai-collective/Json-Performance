
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16793 | 0.0970128 | 324.43ms | 56369 | 30 | 289.338 | 3201.2 | 0.0531333 | 0.146258 | 1(Win) | true |
| simdjson (reflection) | 14330.3 | 0.077937 | 378.414ms | 56369 | 30 | 256.437 | 3751.33 | 0.01688 | 0.171641 | 2(Loss) | true |
| Glaze | 5234.57 | 0.342405 | 1027.06ms | 56369 | 320 | 395684 | 10269.7 | 0.00919046 | 0.47174 | 3(Loss) | true |
