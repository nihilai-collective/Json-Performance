
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21902.4 | 0.180787 | 2085.33ms | 466906 | 2560 | 3.45822e+06 | 20330 | 0.145663 | 0.112862 | 1(Win) | true |
| simdjson (ondemand) | 17636.1 | 0.236622 | 2544.78ms | 466906 | 1280 | 4.56853e+06 | 25248 | 0.151541 | 0.140207 | 2(Loss) | true |
| Glaze | 1657.32 | 0.19087 | 7177.65ms | 466906 | 160 | 4.20767e+07 | 268672 | 0.0739201 | 1.49369 | 3(Loss) | true |
