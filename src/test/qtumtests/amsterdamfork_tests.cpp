#include <boost/test/unit_test.hpp>
#include <test/qtumtests/test_utils.h>
#include <qtum/qtumutils.h>
#include <chainparams.h>

namespace AmsterdamTest{

const dev::u256 GASLIMIT = dev::u256(500000);
const dev::Address SENDERADDRESS = dev::Address("0101010101010101010101010101010101010101");
const dev::h256 HASHTX = dev::h256(ParseHex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));
const dev::h256 CONTRACT_CREATED_EVENT = dev::h256(ParseHex("d641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c4"));
const dev::h256 TRANSFER_EVENT = dev::h256(ParseHex("ddf252ad1be2c89b69c2b068fc378daa952ba7f163c4a11628f55a4df523b3ef"));

std::vector<unsigned char> concat(
    const std::vector<unsigned char>& a,
    const std::vector<unsigned char>& b)
{
    std::vector<unsigned char> result;
    result.reserve(a.size() + b.size());
    result.insert(result.end(), a.begin(), a.end());
    result.insert(result.end(), b.begin(), b.end());
    return result;
}

// Codes used to check that amsterdam fork
const std::vector<valtype> CODE = {
    // EIP-7708
    /*
    // SPDX-License-Identifier: MIT
    pragma solidity ^0.8.20;

    contract TempContract {
        constructor() payable {}

        receive() external payable {}

        function destroy(address payable beneficiary) external {
            selfdestruct(beneficiary);
        }
    }

    contract Factory {
        event ContractCreated(
            address indexed tempContract,
            bool indexed fundedInConstructor,
            uint256 amount
        );

        /// Create empty contract -> fund it -> destroy it
        function depositCreateEmptyThenFund() external payable {
            require(msg.value > 0, "No ETH sent");

            TempContract temp = new TempContract();

            emit ContractCreated(
                address(temp),
                false,
                msg.value
            );

            (bool success, ) = address(temp).call{value: msg.value}("");
            require(success, "Funding failed");

            temp.destroy(payable(msg.sender));
        }

        /// Create funded contract -> destroy it
        function depositCreateFunded() external payable {
            require(msg.value > 0, "No ETH sent");

            TempContract temp = new TempContract{value: msg.value}();

            emit ContractCreated(
                address(temp),
                true,
                msg.value
            );

            temp.destroy(payable(msg.sender));
        }
    }
    */
    valtype(ParseHex("6080604052348015600e575f5ffd5b506106498061001c5f395ff3fe608060405260043610610028575f3560e01c8063cd63d3b21461002c578063e2f110fa14610036575b5f5ffd5b610034610040565b005b61003e610168565b005b5f3411610082576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016100799061039c565b60405180910390fd5b5f3460405161009090610335565b6040518091039082f09050801580156100ab573d5f5f3e3d5ffd5b509050600115158173ffffffffffffffffffffffffffffffffffffffff167fd641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c4346040516100f891906103d2565b60405180910390a38073ffffffffffffffffffffffffffffffffffffffff1662f55d9d336040518263ffffffff1660e01b8152600401610138919061042a565b5f604051808303815f87803b15801561014f575f5ffd5b505af1158015610161573d5f5f3e3d5ffd5b5050505050565b5f34116101aa576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016101a19061039c565b60405180910390fd5b5f6040516101b790610335565b604051809103905ff0801580156101d0573d5f5f3e3d5ffd5b5090505f15158173ffffffffffffffffffffffffffffffffffffffff167fd641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c43460405161021c91906103d2565b60405180910390a35f8173ffffffffffffffffffffffffffffffffffffffff163460405161024990610470565b5f6040518083038185875af1925050503d805f8114610283576040519150601f19603f3d011682016040523d82523d5f602084013e610288565b606091505b50509050806102cc576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016102c3906104ce565b60405180910390fd5b8173ffffffffffffffffffffffffffffffffffffffff1662f55d9d336040518263ffffffff1660e01b8152600401610304919061042a565b5f604051808303815f87803b15801561031b575f5ffd5b505af115801561032d573d5f5f3e3d5ffd5b505050505050565b610127806104ed83390190565b5f82825260208201905092915050565b7f4e6f204554482073656e740000000000000000000000000000000000000000005f82015250565b5f610386600b83610342565b915061039182610352565b602082019050919050565b5f6020820190508181035f8301526103b38161037a565b9050919050565b5f819050919050565b6103cc816103ba565b82525050565b5f6020820190506103e55f8301846103c3565b92915050565b5f73ffffffffffffffffffffffffffffffffffffffff82169050919050565b5f610414826103eb565b9050919050565b6104248161040a565b82525050565b5f60208201905061043d5f83018461041b565b92915050565b5f81905092915050565b50565b5f61045b5f83610443565b91506104668261044d565b5f82019050919050565b5f61047a82610450565b9150819050919050565b7f46756e64696e67206661696c65640000000000000000000000000000000000005f82015250565b5f6104b8600e83610342565b91506104c382610484565b602082019050919050565b5f6020820190508181035f8301526104e5816104ac565b905091905056fe6080604052610116806100115f395ff3fe608060405260043610601d575f3560e01c8062f55d9d146027576023565b36602357005b5f5ffd5b3480156031575f5ffd5b50604860048036038101906044919060ba565b604a565b005b8073ffffffffffffffffffffffffffffffffffffffff16ff5b5f5ffd5b5f73ffffffffffffffffffffffffffffffffffffffff82169050919050565b5f608e826067565b9050919050565b609c816086565b811460a5575f5ffd5b50565b5f8135905060b4816095565b92915050565b5f6020828403121560cc5760cb6063565b5b5f60d78482850160a8565b9150509291505056fea2646970667358221220f28769d8f58aa866ea552a92cc02b4c01341b9c024d8a26e0034c0781063376f64736f6c63430008220033a264697066735822122060ce9800649945164a0739a2d42dd58c5a40e061dcd4ce915eddbe47c86d4c6d64736f6c63430008220033")),
    // depositCreateEmptyThenFund()
    valtype(ParseHex("e2f110fa")),
    // depositCreateFunded()
    valtype(ParseHex("cd63d3b2")),
};

// Codes IDs used to check that amsterdam fork is present
enum class CodeID
{
    transferLogContract = 0,
    depositCreateEmptyThenFund,
    depositCreateFunded,
};

// Get the code identified by the ID
valtype getCode(CodeID id)
{
    return CODE[(int)id];
}

// Get the code identified by the ID
valtype getCode(CodeID id, dev::h256 nWord)
{
    valtype vCode = getCode(id);
    valtype vWord = nWord.asBytes();
    return concat(vCode, vWord);
}

void genesisLoading(){
    const CChainParams& chainparams = Params();
    int coinbaseMaturity = Params().GetConsensus().CoinbaseMaturity(0);
    int forkHeight = coinbaseMaturity + 499;
    dev::eth::EVMConsensus evmConsensus;
    evmConsensus.QIP6Height = coinbaseMaturity;
    evmConsensus.QIP7Height = coinbaseMaturity;
    evmConsensus.nMuirGlacierHeight = coinbaseMaturity;
    evmConsensus.nLondonHeight = coinbaseMaturity;
    evmConsensus.nShanghaiHeight = coinbaseMaturity;
    evmConsensus.nCancunHeight = coinbaseMaturity;
    evmConsensus.nPectraHeight = coinbaseMaturity;
    evmConsensus.nOsakaHeight = coinbaseMaturity;
    evmConsensus.nAmsterdamHeight = forkHeight;
    UpdateAmsterdamHeight(forkHeight);
    dev::eth::ChainParams cp(chainparams.EVMGenesisInfo(evmConsensus));
    globalState->populateFrom(cp.genesisState);
    globalSealEngine = std::unique_ptr<dev::eth::SealEngineFace>(cp.createSealEngine());
    globalState->db().commit();
}

void createNewBlocks(TestChain100Setup* testChain100Setup, size_t n){
    std::function<void(size_t n)> generateBlocks = [&](size_t n){
        dev::h256 oldHashStateRoot = globalState->rootHash();
        dev::h256 oldHashUTXORoot = globalState->rootHashUTXO();
        for(size_t i = 0; i < n; i++){
            testChain100Setup->CreateAndProcessBlock({}, GetScriptForRawPubKey(testChain100Setup->coinbaseKey.GetPubKey()));
        }
        globalState->setRoot(oldHashStateRoot);
        globalState->setRootUTXO(oldHashUTXORoot);
    };

    generateBlocks(n);
}
BOOST_FIXTURE_TEST_SUITE(amsterdamfork_tests, TestChain100Setup)
BOOST_AUTO_TEST_CASE(max_code_size_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    BOOST_CHECK(globalSealEngine->getQtumSchedule().maxCodeSize == 0x10000);
}

BOOST_AUTO_TEST_CASE(max_code_size_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    BOOST_CHECK(globalSealEngine->getQtumSchedule().maxCodeSize == 0x6000);
}

BOOST_AUTO_TEST_CASE(transfer_log_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::transferLogContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK(result.first[0].execRes.excepted == dev::eth::TransactionException::None);

    // Create transfer log transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txOsaka;
    txOsaka.push_back(createQtumTransaction(getCode(CodeID::depositCreateEmptyThenFund), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txOsaka.push_back(createQtumTransaction(getCode(CodeID::depositCreateFunded), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txOsaka, *m_node.chainman);

    // Check deposit, create empty contract, then fund
    BOOST_CHECK(result.first[0].execRes.excepted == dev::eth::TransactionException::None);
    BOOST_CHECK(result.first[0].execRes.gasUsed == 293135);
    BOOST_CHECK(result.first[0].execRes.output.size() == 0);
    BOOST_CHECK(result.first[0].txRec.log().size() == 4);

    // Check the deposit function transfer log
    BOOST_CHECK(result.first[0].txRec.log()[0].address == dev::SystemAddress);
    BOOST_CHECK(dev::h256(result.first[0].txRec.log()[0].data) == dev::h256(COIN));
    BOOST_CHECK(result.first[0].txRec.log()[0].topics.size() == 3);
    BOOST_CHECK(result.first[0].txRec.log()[0].topics[0] == TRANSFER_EVENT);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[0].topics[1]) == SENDERADDRESS);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[0].topics[2]) == proxy);

    // Check the contract created event log
    BOOST_CHECK(result.first[0].txRec.log()[1].address == proxy);
    BOOST_CHECK(dev::h256(result.first[0].txRec.log()[1].data) == dev::h256(COIN));
    BOOST_CHECK(result.first[0].txRec.log()[1].topics.size() == 3);
    BOOST_CHECK(result.first[0].txRec.log()[1].topics[0] == CONTRACT_CREATED_EVENT);
    dev::Address contractAddress = dev::right160(result.first[0].txRec.log()[1].topics[1]);
    BOOST_CHECK(contractAddress != dev::ZeroAddress);
    BOOST_CHECK(result.first[0].txRec.log()[1].topics[2] == dev::h256(0));

    // Check the create contract transfer log
    BOOST_CHECK(result.first[0].txRec.log()[2].address == dev::SystemAddress);
    BOOST_CHECK(dev::h256(result.first[0].txRec.log()[2].data) == dev::h256(COIN));
    BOOST_CHECK(result.first[0].txRec.log()[2].topics.size() == 3);
    BOOST_CHECK(result.first[0].txRec.log()[2].topics[0] == TRANSFER_EVENT);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[2].topics[1]) == proxy);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[2].topics[2]) == contractAddress);

    // Check the self-destruct contract transfer log
    BOOST_CHECK(result.first[0].txRec.log()[3].address == dev::SystemAddress);
    BOOST_CHECK(dev::h256(result.first[0].txRec.log()[3].data) == dev::h256(COIN));
    BOOST_CHECK(result.first[0].txRec.log()[3].topics.size() == 3);
    BOOST_CHECK(result.first[0].txRec.log()[3].topics[0] == TRANSFER_EVENT);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[3].topics[1]) == contractAddress);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[3].topics[2]) == SENDERADDRESS);

    // Check deposit, create funded
    BOOST_CHECK(result.first[1].execRes.excepted == dev::eth::TransactionException::CreateWithValue);
    BOOST_CHECK(result.first[1].execRes.gasUsed == 500000);
    BOOST_CHECK(result.first[1].execRes.output.size() == 0);
}

BOOST_AUTO_TEST_CASE(transfer_log_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::transferLogContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK(result.first[0].execRes.excepted == dev::eth::TransactionException::None);

    // Create transfer log transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txOsaka;
    txOsaka.push_back(createQtumTransaction(getCode(CodeID::depositCreateEmptyThenFund), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txOsaka.push_back(createQtumTransaction(getCode(CodeID::depositCreateFunded), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txOsaka, *m_node.chainman);

    // Check deposit, create empty contract, then fund
    BOOST_CHECK(result.first[0].execRes.excepted == dev::eth::TransactionException::None);
    BOOST_CHECK(result.first[0].execRes.gasUsed == 126735);
    BOOST_CHECK(result.first[0].execRes.output.size() == 0);
    BOOST_CHECK(result.first[0].txRec.log().size() == 1);

    // Check the contract created event log
    BOOST_CHECK(result.first[0].txRec.log()[0].address == proxy);
    BOOST_CHECK(dev::h256(result.first[0].txRec.log()[0].data) == dev::h256(COIN));
    BOOST_CHECK(result.first[0].txRec.log()[0].topics.size() == 3);
    BOOST_CHECK(result.first[0].txRec.log()[0].topics[0] == CONTRACT_CREATED_EVENT);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[0].topics[1]) != dev::ZeroAddress);
    BOOST_CHECK(result.first[0].txRec.log()[0].topics[2] == dev::h256(0));

    // Check deposit, create funded
    BOOST_CHECK(result.first[1].execRes.excepted == dev::eth::TransactionException::CreateWithValue);
    BOOST_CHECK(result.first[1].execRes.gasUsed == 500000);
    BOOST_CHECK(result.first[1].execRes.output.size() == 0);
}

BOOST_AUTO_TEST_CASE(empty_test_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    dev::h256 hashTx(HASHTX);
}

BOOST_AUTO_TEST_CASE(empty_test_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    dev::h256 hashTx(HASHTX);
}

BOOST_AUTO_TEST_SUITE_END()

}
