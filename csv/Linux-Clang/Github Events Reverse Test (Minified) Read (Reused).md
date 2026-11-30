
----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1161.7 | 0.0382256 | 5687.4ms | 53331 | 1280 | 358500 | 43781 | 0.0392657 | 4.36002 | 16.6527 | 3.32408 | 0.0129273 | 2.65881e-05 | 9.97602e-06 | 1(Win) | true |
| simdjson (ondemand) | 477.635 | 0.393527 | 6200.04ms | 53331 | 40 | 7.02385e+06 | 106484 | 0.00300524 | 10.7001 | 38.5023 | 6.84097 | 0.0675883 | 4.54707e-05 | 3.32827e-05 | 2(Loss) | true |
