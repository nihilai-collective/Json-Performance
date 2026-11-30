
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6937.56 | 0.267939 | 6519.17ms | 466906 | 1280 | 3.78552e+07 | 64183.4 | 1.3225 | 1(Win) | true |
| simdjson (ondemand) | 6839.14 | 0.0860706 | 6483.27ms | 466906 | 4890 | 1.53559e+07 | 65107 | 0.878252 | 2(Loss) | true |
| Glaze | 1708.48 | 0.300789 | 7215.96ms | 466906 | 40 | 2.45823e+07 | 260627 | 0.0711622 | 3(Loss) | true |
