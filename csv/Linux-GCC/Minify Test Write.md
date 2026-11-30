
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25620.6 | 0.0865051 | 1730.74ms | 466906 | 4890 | 1.10529e+06 | 17379.6 | 0.112085 | 0.0964659 | 1(Win) | true |
| simdjson (ondemand) | 15257.5 | 0.084709 | 2921.48ms | 466906 | 4890 | 2.98853e+06 | 29184 | 0.182024 | 0.162106 | 2(Loss) | true |
| Glaze | 2478.41 | 0.0500283 | 9378.16ms | 466906 | 2560 | 2.06815e+07 | 179662 | 0.167759 | 0.998786 | 3(Loss) | true |
