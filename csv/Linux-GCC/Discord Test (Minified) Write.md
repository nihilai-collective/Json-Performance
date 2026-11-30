
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15940.6 | 0.190825 | 338.15ms | 56369 | 4890 | 202513 | 3372.38 | 0.097629 | 0.154072 | 1(Win) | true |
| simdjson (reflection) | 13802 | 0.0403015 | 395.733ms | 56369 | 80 | 197.119 | 3894.91 | 0.0709762 | 0.178138 | 2(Loss) | true |
| Glaze | 5257.68 | 0.323629 | 1031.88ms | 56369 | 320 | 350378 | 10224.6 | 0.13878 | 0.469697 | 3(Loss) | true |
