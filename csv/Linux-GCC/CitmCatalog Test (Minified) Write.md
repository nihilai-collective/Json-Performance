
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9196.3 | 0.0851423 | 5229.86ms | 500299 | 4890 | 9.54185e+06 | 51882 | 0.0425092 | 0.269064 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 9157.81 | 0.363826 | 5297.08ms | 500299 | 160 | 5.74888e+06 | 52100 | 0.176093 | 0.270187 | 1(Tie) | true |
| Glaze | 3505.18 | 0.0794461 | 7071.73ms | 500299 | 1280 | 1.4969e+07 | 136119 | 0.0941703 | 0.706105 | 3(Loss) | true |
