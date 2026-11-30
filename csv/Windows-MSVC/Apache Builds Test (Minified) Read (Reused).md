
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1305.99 | 0.147216 | 8849.39ms | 94653 | 640 | 6.62646e+06 | 69118.6 | 0.028718 | 1.89504 | 1(Win) | true |
| simdjson (ondemand) | 1208.26 | 0.1818 | 9171.84ms | 94653 | 1280 | 2.36127e+07 | 74709.1 | 0.0501152 | 2.04842 | 2(Loss) | true |
| Glaze | 1055.43 | 0.221515 | 5236.97ms | 94653 | 320 | 1.14859e+07 | 85527.2 | 0.100581 | 2.34504 | 3(Loss) | true |
| Jsonifier (two-stage) | 1041.91 | 0.218375 | 5440.6ms | 94653 | 640 | 2.29082e+07 | 86636.9 | 0.172351 | 2.37536 | 4(Loss) | true |
