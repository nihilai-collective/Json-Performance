
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2344.87 | 0.18546 | 3336.39ms | 65103 | 1280 | 3.08657e+06 | 26477.8 | 0.427078 | 1(Win) | true |
| Glaze | 2262.32 | 0.141449 | 3427.41ms | 65103 | 640 | 964435 | 27444 | 0.226856 | 2(Loss) | true |
| Jsonifier (two-stage) | 2219.93 | 0.669092 | 4045.8ms | 65103 | 80 | 2.80146e+06 | 27968 | 0.137112 | 3(Loss) | true |
| simdjson (reflection) | 1736.99 | 0.217126 | 4815.25ms | 65103 | 40 | 240929 | 35744 | 2.51468 | 4(Loss) | true |
| simdjson (ondemand) | 1524.24 | 0.173275 | 4678.46ms | 65103 | 4890 | 2.43596e+07 | 40733 | 0.0685488 | 5(Loss) | true |
