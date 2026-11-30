
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2992.35 | 0.0452752 | 9230.84ms | 466906 | 2560 | 1.16197e+07 | 148805 | 0.435385 | 1(Win) | true |
| Jsonifier (two-stage) | 2361.06 | 0.257321 | 5818.11ms | 466906 | 40 | 9.42006e+06 | 188592 | 0.093448 | 2(Loss) | true |
| Glaze | 1979.58 | 0.363662 | 6560.68ms | 466906 | 320 | 2.14121e+08 | 224935 | 0.436787 | 3(Loss) | true |
| simdjson (ondemand) | 762.951 | 0.323358 | 7339.13ms | 466906 | 640 | 2.27936e+09 | 583624 | 1.13532 | 4(Loss) | true |
