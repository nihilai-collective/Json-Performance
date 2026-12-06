
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1640.87 | 0.203611 | 7086.45ms | 94653 | 1280 | 1.60596e+07 | 55012.4 | 0.65042 | 1(Win) | true |
| Jsonifier (two-stage) | 1591.21 | 0.0605912 | 7351.36ms | 94653 | 40 | 47259.8 | 56729.2 | 0.0049208 | 2(Loss) | true |
| Glaze | 1398.6 | 0.0733606 | 8016.33ms | 94653 | 4890 | 1.09627e+07 | 64542 | 0.151087 | 3(Loss) | true |
| simdjson (ondemand) | 1046.8 | 0.106901 | 5268.68ms | 94653 | 2560 | 2.17543e+07 | 86232.1 | 0.756062 | 4(Loss) | true |
