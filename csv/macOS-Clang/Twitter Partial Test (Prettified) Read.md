
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5660.3 | 0.238777 | 5536.11ms | 631514 | 160 | 1.03275e+07 | 106401 | 0.160251 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5648.82 | 0.244103 | 5488.33ms | 631514 | 80 | 5.41858e+06 | 106617 | 0.0722629 | 1(Tie) | true |
| simdjson (ondemand) | 4863.68 | 0.057784 | 6396.69ms | 631514 | 1280 | 6.55331e+06 | 123828 | 0.109711 | 3(Loss) | true |
| Glaze | 2751.26 | 0.0511246 | 5715.84ms | 631514 | 1280 | 1.60315e+07 | 218903 | 0.197753 | 4(Loss) | true |
