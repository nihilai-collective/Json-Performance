
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21583.3 | 0.706825 | 2105.34ms | 466906 | 160 | 3.40226e+06 | 20630.6 | 0.220664 | 0.114506 | 1(Win) | true |
| simdjson (ondemand) | 19141.9 | 0.750591 | 2373.03ms | 466906 | 640 | 1.95108e+07 | 23261.9 | 0.676242 | 0.129134 | 2(Loss) | true |
| Glaze | 1685.76 | 0.415268 | 7059.79ms | 466906 | 30 | 3.60949e+07 | 264140 | 0.11244 | 1.46851 | 3(Loss) | true |
