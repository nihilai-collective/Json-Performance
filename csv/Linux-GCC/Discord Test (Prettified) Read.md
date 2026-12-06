
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2890 | 0.0888767 | 2776.89ms | 83958 | 2560 | 1.55219e+06 | 27705.4 | 0.0634529 | 0.85584 | 1(Win) | true |
| Jsonifier (two-stage) | 2637.87 | 0.269563 | 3063.41ms | 83958 | 320 | 2.14233e+06 | 30353.5 | 0.033842 | 0.937721 | 2(Loss) | true |
| simdjson (reflection) | 2505.07 | 0.112404 | 3211.4ms | 83958 | 640 | 826088 | 31962.6 | 0.0816305 | 0.987517 | 3(Loss) | true |
| simdjson (ondemand) | 2105.33 | 0.0550115 | 3835.63ms | 83958 | 4890 | 2.14042e+06 | 38031.3 | 0.111116 | 1.17517 | 4(Loss) | true |
| Glaze | 2010.51 | 0.0535025 | 3998.21ms | 83958 | 4890 | 2.22008e+06 | 39825 | 0.051775 | 1.23058 | 5(Loss) | true |
