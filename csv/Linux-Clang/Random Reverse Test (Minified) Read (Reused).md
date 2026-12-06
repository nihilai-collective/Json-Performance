
----
### Random Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 978.414 | 0.153894 | 6576.37ms | 461466 | 40 | 1.91661e+07 | 449797 | 0.0107907 | 5.16496 | 25.0803 | 4.92894 | 0.0082726 | 0.0166086 | 1.05642e-05 | 1(Win) | true |
| simdjson (ondemand) | 553.666 | 0.143166 | 5467.09ms | 461466 | 40 | 5.17995e+07 | 794862 | 0.0816791 | 9.09585 | 44.1611 | 7.87105 | 0.0191103 | 0.0241552 | 1.01849e-05 | 2(Loss) | true |
