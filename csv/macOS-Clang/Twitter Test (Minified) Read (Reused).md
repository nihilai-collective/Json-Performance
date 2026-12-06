
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3008.75 | 0.157344 | 9076.98ms | 466906 | 160 | 8.67572e+06 | 147994 | 0.0438761 | 1(Win) | true |
| Jsonifier (two-stage) | 2320.46 | 0.246153 | 5632.64ms | 466906 | 40 | 8.92448e+06 | 191892 | 0.701481 | 2(Loss) | true |
| Glaze | 2130.84 | 0.085909 | 6078.41ms | 466906 | 640 | 2.06259e+07 | 208967 | 0.218384 | 3(Loss) | true |
| simdjson (ondemand) | 919.424 | 0.200744 | 6472.94ms | 466906 | 40 | 3.7807e+07 | 484299 | 0.0609103 | 4(Loss) | true |
