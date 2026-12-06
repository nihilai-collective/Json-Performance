
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2836.13 | 0.131073 | 9801.81ms | 466906 | 160 | 6.77567e+06 | 157002 | 0.241958 | 1(Win) | true |
| Jsonifier (two-stage) | 2370.56 | 0.332039 | 5825.37ms | 466906 | 30 | 1.16696e+07 | 187836 | 0.245924 | 2(Loss) | true |
| Glaze | 2173.59 | 0.170333 | 6189.04ms | 466906 | 80 | 9.74077e+06 | 204858 | 0.134518 | 3(Loss) | true |
| simdjson (reflection) | 1534.67 | 0.101889 | 8384.75ms | 466906 | 320 | 2.79662e+07 | 290144 | 0.347854 | 4(Loss) | true |
| simdjson (ondemand) | 1196.81 | 0.134256 | 5243.43ms | 466906 | 640 | 1.59681e+08 | 372051 | 0.0526532 | 5(Loss) | true |
