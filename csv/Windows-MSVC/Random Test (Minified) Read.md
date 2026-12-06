
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 783.62 | 0.187441 | 7241.94ms | 461466 | 160 | 1.77303e+08 | 561609 | 1.05151 | 3.15916 | 1(Win) | true |
| Jsonifier (two-stage) | 711.514 | 0.271277 | 8150.37ms | 461466 | 80 | 2.25232e+08 | 618524 | 0.624787 | 3.47941 | 2(Loss) | true |
| Glaze | 561.407 | 0.159262 | 10062.9ms | 461466 | 640 | 9.97541e+08 | 783903 | 0.579266 | 4.40977 | 3(Loss) | true |
| simdjson (ondemand) | 428.901 | 0.202589 | 6448.99ms | 461466 | 80 | 3.45692e+08 | 1.02608e+06 | 0.997303 | 5.77219 | 4(Loss) | true |
