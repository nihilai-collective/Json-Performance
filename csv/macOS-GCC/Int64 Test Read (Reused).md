
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1426 | 0.84562 | 92.876ms | 1313 | 2560 | 141149 | 878.1 | 0.0796541 | 1(Win) | true |
| Glaze | 844.694 | 0.69753 | 152.267ms | 1313 | 2560 | 273714 | 1482.4 | 3.08762 | 2(Loss) | true |
| simdjson (reflection) | 774.086 | 0.452348 | 169.376ms | 1313 | 4890 | 261822 | 1617.62 | 1.59287 | 3(Loss) | true |
| simdjson (ondemand) | 281.394 | 0.396412 | 432.88ms | 1313 | 2560 | 796589 | 4449.9 | 0.313345 | 4(Loss) | true |
