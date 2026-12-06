
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26772.3 | 0.205421 | 1750.37ms | 466906 | 30 | 35018.7 | 16632 | 0.347713 | 0.0923301 | 1(Win) | true |
| simdjson (ondemand) | 19488.2 | 0.136348 | 2214.91ms | 466906 | 1280 | 1.24229e+06 | 22848.5 | 0.0518366 | 0.126882 | 2(Loss) | true |
| Glaze | 2669.28 | 0.165539 | 8397.93ms | 466906 | 1280 | 9.76068e+07 | 166815 | 0.126003 | 0.927349 | 3(Loss) | true |
