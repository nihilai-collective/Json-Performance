
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 885.288 | 0.197777 | 588.468ms | 5094 | 40 | 4711.54 | 5487.5 | 0.106189 | 2.77609 | 1(Win) | true |
| Jsonifier (two-stage) | 731.654 | 0.195772 | 672.121ms | 5094 | 4890 | 826262 | 6639.78 | 0.29635 | 3.3566 | 2(Loss) | true |
| Glaze | 580.224 | 0.595413 | 850.587ms | 5094 | 640 | 1.59053e+06 | 8372.66 | 0.271332 | 4.24961 | 3(Loss) | true |
| simdjson (ondemand) | 436.676 | 0.150101 | 1147.97ms | 5094 | 40 | 11153.8 | 11125 | 0.164523 | 5.64214 | 4(Loss) | true |
