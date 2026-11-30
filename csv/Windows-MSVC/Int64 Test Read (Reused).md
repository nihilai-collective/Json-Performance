
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1545 | 0.149434 | 84.8309ms | 1313 | 640 | 938.747 | 810.469 | 0.290023 | 1.55041 | 1(Win) | true |
| Glaze | 433.573 | 0.212452 | 291.869ms | 1313 | 4890 | 184093 | 2888.04 | 0.161044 | 5.62221 | 2(Loss) | true |
| simdjson (ondemand) | 330.912 | 0.176565 | 381.893ms | 1313 | 4890 | 218284 | 3784.01 | 0.145363 | 7.41677 | 3(Loss) | true |
