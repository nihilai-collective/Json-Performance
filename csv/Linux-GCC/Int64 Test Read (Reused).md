
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2014.79 | 0.0432225 | 65.1112ms | 1313 | 320 | 23.0908 | 621.491 | 0.0115663 | 1.17816 | 1(Win) | true |
| simdjson (reflection) | 1126.13 | 0.0818698 | 114.47ms | 1313 | 40 | 33.1481 | 1111.92 | 0.203515 | 2.14747 | 2(Loss) | true |
| Glaze | 1037.7 | 0.0493058 | 123.807ms | 1313 | 80 | 28.3188 | 1206.69 | 0.0962454 | 2.33332 | 3(Loss) | true |
| simdjson (ondemand) | 360.91 | 0.0181568 | 368.524ms | 1313 | 80 | 31.7467 | 3469.49 | 0.0147695 | 6.80928 | 4(Loss) | true |
