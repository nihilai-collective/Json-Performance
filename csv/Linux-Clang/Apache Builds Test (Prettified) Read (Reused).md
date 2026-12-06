
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2655.4 | 0.0908323 | 5751.36ms | 124597 | 4890 | 8.07874e+06 | 44748.3 | 0.0527531 | 0.931813 | 1(Win) | true |
| Jsonifier | 2506.88 | 0.0886746 | 6120.49ms | 124597 | 4890 | 8.63883e+06 | 47399.5 | 0.384624 | 0.987079 | 2(Loss) | true |
| Glaze | 2079.56 | 0.247945 | 7213.93ms | 124597 | 160 | 3.21146e+06 | 57139.5 | 0.0499077 | 1.19002 | 3(Loss) | true |
| simdjson (ondemand) | 1725.62 | 0.0950827 | 8316.09ms | 124597 | 2560 | 1.09741e+07 | 68859.2 | 0.130808 | 1.43416 | 4(Loss) | true |
