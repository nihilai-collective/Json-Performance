
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1416.11 | 0.0799232 | 87.0812ms | 1213 | 1280 | 545.611 | 816.891 | 0.0361639 | 1(Win) | true |
| Glaze | 729.191 | 0.43528 | 163.964ms | 1213 | 40 | 1907.38 | 1586.42 | 2.45188 | 2(Loss) | true |
| simdjson (ondemand) | 267.056 | 0.0526712 | 459.69ms | 1213 | 80 | 416.441 | 4331.7 | 0.154913 | 3(Loss) | true |
