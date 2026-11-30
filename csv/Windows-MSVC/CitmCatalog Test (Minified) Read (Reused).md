
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1969.6 | 0.0362927 | 7077.44ms | 500299 | 640 | 4.94678e+06 | 242244 | 0.0141238 | 1.54302 | 1(Win) | true |
| Jsonifier (two-stage) | 1490.11 | 0.0848455 | 9078.72ms | 500299 | 640 | 4.72347e+07 | 320193 | 0.0142512 | 2.03944 | 2(Loss) | true |
| Glaze | 1005.62 | 0.132034 | 6507.77ms | 500299 | 160 | 6.27886e+07 | 474456 | 0.0276709 | 3.0223 | 3(Loss) | true |
| simdjson (ondemand) | 741.426 | 0.0859914 | 8564.75ms | 500299 | 40 | 1.22488e+07 | 643520 | 0.0191691 | 4.0992 | 4(Loss) | true |
