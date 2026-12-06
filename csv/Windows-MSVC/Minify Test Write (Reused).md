
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22052.8 | 0.154182 | 2024.89ms | 466906 | 4890 | 4.73924e+06 | 20191.4 | 0.180536 | 0.112033 | 1(Win) | true |
| simdjson (ondemand) | 19544.4 | 0.145243 | 2306.66ms | 466906 | 4890 | 5.35444e+06 | 22782.9 | 0.948016 | 0.126486 | 2(Loss) | true |
| Glaze | 1631.98 | 0.438424 | 6914.91ms | 466906 | 40 | 5.72374e+07 | 272845 | 0.204216 | 1.51687 | 3(Loss) | true |
