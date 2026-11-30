
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18369.2 | 0.0376613 | 1448.1ms | 136037 | 4890 | 34596.8 | 7062.65 | 0.0430139 | 0.271385 | 0.922971 | 0.125973 | 2.82583e-05 | 3.90246e-06 | 1.52431e-06 | 1(Win) | true |
| Glaze | 7142.89 | 0.0355405 | 2566.18ms | 136076 | 2560 | 106734 | 18168 | 0.0725058 | 0.696214 | 3.7982 | 0.637872 | 7.80814e-05 | 1.11266e-05 | 7.50959e-06 | 2(Loss) | true |
| simdjson (reflection) | 604.72 | 0.190926 | 5651.94ms | 136037 | 640 | 1.07378e+08 | 214537 | 0.0327323 | 8.18157 | 34.726 | 7.10955 | 0.026478 | 0.0115912 | 0.000112619 | 3(Loss) | true |
