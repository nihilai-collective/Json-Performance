
----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 918.49 | 0.0315409 | 892.893ms | 1691 | 2560 | 785.101 | 1755.78 | 0.0629792 | 5.73647 | 20.453 | 4.16381 | 0.00251931 | 0.00013606 | 3.28023e-05 | 1(Win) | true |
| simdjson (ondemand) | 682.687 | 0.0433572 | 956.857ms | 1691 | 4890 | 5129.51 | 2362.23 | 0.064405 | 7.643 | 30.194 | 5.40627 | 0.0030641 | 9.68679e-05 | 8.10256e-06 | 2(Loss) | true |
