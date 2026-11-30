
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15074.8 | 0.786205 | 368.243ms | 58581 | 640 | 543328 | 3706 | 1.12421 | 1(Win) | true |
| simdjson (reflection) | 12253.7 | 0.21049 | 478.6ms | 58581 | 4890 | 450352 | 4559.21 | 0.445275 | 2(Loss) | true |
| Glaze | 4345.48 | 0.408147 | 1297.09ms | 58581 | 640 | 1.76218e+06 | 12856.4 | 0.356523 | 3(Loss) | true |
