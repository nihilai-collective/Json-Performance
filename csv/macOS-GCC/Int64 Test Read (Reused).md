
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1318.22 | 0.768184 | 101.978ms | 1313 | 2560 | 136310 | 949.9 | 0.0526648 | 1(Win) | true |
| Glaze | 951.645 | 0.815443 | 136.601ms | 1313 | 2560 | 294718 | 1315.8 | 0.136612 | 2(Loss) | true |
| simdjson (reflection) | 625.337 | 1.40613 | 181.771ms | 1313 | 320 | 253689 | 2002.4 | 0.846092 | 3(Loss) | true |
| simdjson (ondemand) | 269.308 | 1.44562 | 485.631ms | 1313 | 160 | 722864 | 4649.6 | 2.08895 | 4(Loss) | true |
