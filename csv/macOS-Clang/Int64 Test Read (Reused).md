
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1369.86 | 0.293402 | 97.2788ms | 1313 | 160 | 1150.86 | 914.087 | 0.0602055 | 1(Win) | true |
| Glaze | 792.967 | 0.251096 | 167.784ms | 1313 | 80 | 1257.74 | 1579.1 | 0.261909 | 2(Loss) | true |
| simdjson (ondemand) | 313.789 | 0.0480811 | 416.767ms | 1313 | 320 | 1178.02 | 3990.5 | 0.873382 | 3(Loss) | true |
