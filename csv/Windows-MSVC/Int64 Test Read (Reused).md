
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1327.69 | 0.416445 | 98.0878ms | 1313 | 160 | 2468.16 | 943.125 | 0.066313 | 1.80666 | 1(Win) | true |
| Glaze | 403.927 | 0 | 319.212ms | 1313 | 30 | 0 | 3100 | 0.107411 | 6.04422 | 2(Loss) | true |
| simdjson (ondemand) | 289.102 | 0.120402 | 448.01ms | 1313 | 80 | 2175.63 | 4331.25 | 0.144509 | 8.48786 | 3(Loss) | true |
