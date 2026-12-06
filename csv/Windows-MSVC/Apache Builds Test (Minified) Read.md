
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 676.901 | 1.09543 | 6881.4ms | 94653 | 640 | 1.36573e+09 | 133355 | 0.00210908 | 3.65647 | 1(Win) | true |
| Jsonifier (two-stage) | 645.084 | 0.61719 | 7135.53ms | 94653 | 2560 | 1.90947e+09 | 139932 | 0.169966 | 3.83686 | 2(Loss) | true |
| simdjson (ondemand) | 605.26 | 0.737218 | 7673.26ms | 94653 | 1280 | 1.54734e+09 | 149139 | 0.521939 | 4.08951 | 3(Loss) | true |
| Glaze | 569.578 | 0.402387 | 8112.12ms | 94653 | 2560 | 1.0411e+09 | 158483 | 0.874795 | 4.34579 | 4(Loss) | true |
