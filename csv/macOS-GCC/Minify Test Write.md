
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7698.22 | 0.0447206 | 5856.38ms | 466906 | 4890 | 3.27192e+06 | 57841.4 | 0.161998 | 1(Win) | true |
| simdjson (ondemand) | 6796.7 | 0.74426 | 6048.77ms | 466906 | 160 | 3.80392e+07 | 65513.6 | 0.374696 | 2(Loss) | true |
| Glaze | 1708.21 | 0.235283 | 6821.08ms | 466906 | 30 | 1.12843e+07 | 260668 | 0.0655158 | 3(Loss) | true |
