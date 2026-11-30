
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1645.34 | 0.0211652 | 4383.4ms | 53331 | 4890 | 209315 | 30911.7 | 0.127521 | 3.06646 | 11.2076 | 2.11271 | 0.0100496 | 2.71101e-05 | 1.65766e-05 | 1(Win) | true |
| simdjson (ondemand) | 1242.11 | 0.0565543 | 5391.47ms | 53331 | 1280 | 686403 | 40946.7 | 0.126697 | 4.0894 | 15.6032 | 3.002 | 0.0159362 | 8.64735e-05 | 5.92116e-05 | 2(Loss) | true |
