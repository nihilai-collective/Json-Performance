
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 989.251 | 0.302975 | 5199.43ms | 53331 | 4890 | 1.1865e+08 | 51413 | 0.312941 | 2.50053 | 1(Win) | true |
| Jsonifier (two-stage) | 916.908 | 0.251884 | 5580.32ms | 53331 | 2560 | 4.99747e+07 | 55469.5 | 0.614734 | 2.69839 | 2(Loss) | true |
| Glaze | 814.271 | 0.228534 | 6135.29ms | 53331 | 4890 | 9.96395e+07 | 62461.3 | 1.33082 | 3.03861 | 3(Loss) | true |
| simdjson (ondemand) | 627.108 | 0.408672 | 8094.7ms | 53331 | 160 | 1.7577e+07 | 81103.1 | 0.0640027 | 3.94601 | 4(Loss) | true |
