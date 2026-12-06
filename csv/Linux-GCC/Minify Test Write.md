
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25788 | 0.156672 | 1729.11ms | 466906 | 4890 | 3.57862e+06 | 17266.8 | 0.215781 | 0.0958497 | 1(Win) | true |
| simdjson (ondemand) | 16177.6 | 0.11714 | 2784ms | 466906 | 1280 | 1.3306e+06 | 27524.2 | 0.0523762 | 0.152886 | 2(Loss) | true |
| Glaze | 2568.53 | 0.250716 | 8668.58ms | 466906 | 40 | 7.55642e+06 | 173359 | 0.315935 | 0.963754 | 3(Loss) | true |
