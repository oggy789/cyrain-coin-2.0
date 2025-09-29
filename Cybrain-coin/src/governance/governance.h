#pragma once
#include <string>

/**
 * Governance: On-chain proposals, voting.
 */
class Governance {
public:
    Governance();

    bool VoteProposal(const std::string& proposalId, const std::string& voter, bool support);
    std::string SubmitProposal(const std::string& description);
};