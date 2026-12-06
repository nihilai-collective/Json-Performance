
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3342.25 | 0.0860396 | 1923.78ms | 56369 | 2560 | 490276 | 16084.3 | 0.195935 | 0.739529 | 1(Win) | true |
| Jsonifier (two-stage) | 2677.05 | 0.1074 | 2327.86ms | 56369 | 1280 | 595371 | 20080.9 | 0.114829 | 0.923622 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1913.75 | 0.179432 | 3123.69ms | 56369 | 320 | 812941 | 28090.2 | 0.023568 | 1.29246 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1907.27 | 0.135461 | 2968.36ms | 56369 | 640 | 932958 | 28185.7 | 0.0179423 | 1.2969 | 3(Tie) | true |
| simdjson (ondemand) | 1809.33 | 0.0516113 | 3365.09ms | 56369 | 4890 | 1.14986e+06 | 29711.4 | 0.185528 | 1.36713 | 5(Loss) | true |
