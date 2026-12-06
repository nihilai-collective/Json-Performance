
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7778.43 | 0.0641771 | 5770.95ms | 466906 | 4890 | 6.6e+06 | 57245 | 0.046214 | 1(Win) | true |
| simdjson (ondemand) | 7336.62 | 0.0728377 | 6059.39ms | 466906 | 2560 | 5.00288e+06 | 60692.3 | 0.109529 | 2(Loss) | true |
| Glaze | 1750.97 | 0.257665 | 6605.41ms | 466906 | 40 | 1.71741e+07 | 254303 | 0.0734999 | 3(Loss) | true |
