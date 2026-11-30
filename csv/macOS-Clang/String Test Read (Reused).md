
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1509.12 | 0.122019 | 326.747ms | 4215 | 4890 | 51655.1 | 2663.63 | 0.202781 | 1(Win) | true |
| Glaze | 969.584 | 1.20225 | 466.063ms | 4215 | 80 | 198748 | 4145.84 | 0.551414 | 2(Loss) | true |
| simdjson (ondemand) | 774.465 | 0.717084 | 585.052ms | 4215 | 160 | 221642 | 5190.34 | 0.0367134 | 3(Loss) | true |
