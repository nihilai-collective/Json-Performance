
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3348.32 | 0.159006 | 5149.45ms | 699405 | 160 | 1.60527e+07 | 199206 | 0.134391 | 1(Win) | true |
| Glaze | 2520.16 | 0.577143 | 6820.35ms | 699405 | 30 | 6.99988e+07 | 264668 | 0.192261 | 2(Loss) | true |
| simdjson (ondemand) | 1635.63 | 0.137584 | 5753.32ms | 767297 | 80 | 3.031e+07 | 447383 | 0.0609385 | 3(Loss) | true |
